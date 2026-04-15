/* main.c : Project2 sample queries implementation
 * Compile with:
 *   gcc main.c -o main -I"C:/Program Files/MySQL/MySQL Connector C 6.1/include" -L"C:/Program Files/MySQL/MySQL Connector C 6.1/lib" -lmysql
     (YOU SHOULD CHECK PATH OF mysql.h and libmysql.lib FILE!)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mysql.h>

/* ──────────── Database Connection Settings ──────────── */
const char *server   = "localhost";
const char *user     = "root";
const char *password = "1234";
const char *database = "store";

void printResult(MYSQL_RES *res);                   // Print each row of a result set in columns
void executeProductAvailabilityQuery(MYSQL *conn);  // Query1: Check exactly how much of a given UPC each specified store has
void executeTopSellingItemsQuery(MYSQL *conn);      // Query2: Top-selling item per store
void executeStorePerformanceQuery(MYSQL *conn);     // Query3: Stores by highest revenue
void executeVendorStatisticsQuery(MYSQL *conn);     // Query4: Vendor supply and sales statistics
void executeInventoryAlertsQuery(MYSQL *conn);      // Query5: Inventory alerts for items below reorder threshold
void executeVipBundleQuery(MYSQL *conn);            // Query6: For a selected category, list top-10 products bought together by VIP customers
void executeFranchiseComparisonQuery(MYSQL *conn);  // Query7: Compare product variety by franchise type
void displayMenu(); // Menu and I/O/
int getUserChoice();// Get user's input

/* ──────────── Entry Point ──────────── */
int main(void) {
    MYSQL *conn = mysql_init(NULL);
    enum mysql_ssl_mode ssl_mode = SSL_MODE_DISABLED;
    mysql_options(conn, MYSQL_OPT_SSL_MODE, &ssl_mode);

    if (!mysql_real_connect(conn, server, user, password, database, 0, NULL, 0)) {
        fprintf(stderr, "Connection failed: %s\n", mysql_error(conn));
        return EXIT_FAILURE;
    }
    puts("Connected successfully.");

    while (1) {
        displayMenu();
        int choice = getUserChoice();
        switch (choice) {
            case 1: executeProductAvailabilityQuery(conn); break;
            case 2: executeTopSellingItemsQuery(conn);     break;
            case 3: executeStorePerformanceQuery(conn);    break;
            case 4: executeVendorStatisticsQuery(conn);    break;
            case 5: executeInventoryAlertsQuery(conn);     break;
            case 6: executeVipBundleQuery(conn);     break;
            case 7: executeFranchiseComparisonQuery(conn); break;
            case 0: mysql_close(conn);                     return 0;
            default: puts("Invalid choice.");              break;
        }
    }
}

/* Print each row of a result set in columns */
void printResult(MYSQL_RES *res) {
    if (!res) return;
    int nf = mysql_num_fields(res);
    MYSQL_FIELD *fields = mysql_fetch_fields(res);

    /* Header */
    for (int i = 0; i < nf; ++i) 
        printf("|%-28s", fields[i].name);
    printf("\n");

    /* print 28 '-' for readability */
    for (int i = 0; i < nf; ++i)
        printf("----------------------------");
    printf("\n");

    /* Rows */
    MYSQL_ROW row;
    while ((row = mysql_fetch_row(res))) {
        for (int i = 0; i < nf; ++i)
            printf("|%-28s", row[i] ? row[i] : "NULL");
        printf("\n");
    }
    mysql_free_result(res);
}

/* ──────────── Query 1  ────────────
   Product Availability: Find stores carrying specific products with inventory levels */
void executeProductAvailabilityQuery(MYSQL *conn) {
    char productname[128];
    char query[512];

    // Prompt for product name
    printf("Enter the product name: ");
    if (!fgets(productname, sizeof(productname), stdin)) return;
    productname[strcspn(productname, "\n")] = 0; // remove newline

    // Construct the query using product name
    snprintf(query, sizeof(query),
        "SELECT s.ID AS store_ID, s.name AS store_name, "
        "       p.UPC, p.name AS product_name, "
        "       i.quantity "
        "FROM inventory i "
        "JOIN store s ON i.store_ID = s.ID "
        "JOIN product p ON i.UPC = p.UPC "
        "WHERE p.name = '%s' AND i.quantity > 0 "
        "ORDER BY i.quantity DESC;",
        productname);

    // Execute the query
    if (mysql_query(conn, query) == 0) {
        MYSQL_RES *res = mysql_store_result(conn);
        if (res && mysql_num_rows(res) > 0) {
            printf("\n[Stores Carrying \"%s\"]\n", productname);
            printResult(res);
        } else {
            printf("No stores currently carry the product \"%s\".\n", productname);
            if (res) mysql_free_result(res);
        }
    } else {
        fprintf(stderr, "Query-1 error: %s\n", mysql_error(conn));
    }
}

/* ──────────── Query 2 ────────────
   Top-selling item per store */
void executeTopSellingItemsQuery(MYSQL *conn) {
    const char *query =
        "SELECT t.store_ID, st.name AS store_name, "
        "       t.UPC, p.name AS product_name, t.qty "
        "FROM ( "
        "  SELECT s.store_ID, sd.UPC, SUM(sd.quantity) AS qty, "
        "         ROW_NUMBER() OVER (PARTITION BY s.store_ID "
        "                             ORDER BY SUM(sd.quantity) DESC) AS rnk "
        "  FROM sale s "
        "  JOIN saledetail sd ON sd.sale_ID = s.sale_ID "
        "  GROUP BY s.store_ID, sd.UPC "
        ") AS t "
        "JOIN product p ON p.UPC = t.UPC "
        "JOIN store   st ON st.ID = t.store_ID "
        "WHERE t.rnk = 1 "
        "ORDER BY t.qty DESC;";
    if (mysql_query(conn, query) == 0) {
        printf("\n[Top-Selling Product per Store]\n");
        printResult(mysql_store_result(conn));
    } else
        fprintf(stderr, "Query-2 error: %s\n", mysql_error(conn));
}

/* ──────────── Query 3 ────────────
   Stores by highest revenue */
void executeStorePerformanceQuery(MYSQL *conn) {
    const char *query =
        "SELECT s.store_ID, st.name AS store_name, "
        "       ROUND(SUM(sd.quantity * p.price * (1 - sd.discount_rate/100)),2) AS revenue "
        "FROM sale s "
        "JOIN saledetail sd ON sd.sale_ID = s.sale_ID "
        "JOIN product    p  ON p.UPC      = sd.UPC "
        "JOIN store      st ON st.ID      = s.store_ID "
        "WHERE s.status = 'completed' "
        "GROUP BY s.store_ID "
        "ORDER BY revenue DESC "
        "LIMIT 1;";
    if (mysql_query(conn, query) == 0) {
        printf("\n[Top Stores by Total Revenue]\n");
        printResult(mysql_store_result(conn));
    } else
        fprintf(stderr, "Query-3 error: %s\n", mysql_error(conn));
}

/* ──────────── Query 4  ────────────
   Find the vendor with the most diverse products sold and list each of their product names with total quantity sold */
void executeVendorStatisticsQuery(MYSQL *conn) {
    const char *query =
        "WITH vendor_sales AS ( "
        "    SELECT v.ID AS vendor_ID, v.vendor_name, COUNT(DISTINCT sd.UPC) AS product_variety "
        "    FROM vendor v "
        "    JOIN product p ON p.vendor_ID = v.ID "
        "    JOIN saledetail sd ON sd.UPC = p.UPC "
        "    JOIN sale s ON s.sale_ID = sd.sale_ID "
        "    WHERE s.status = 'completed' "
        "    GROUP BY v.ID, v.vendor_name "
        "    ORDER BY product_variety DESC "
        "    LIMIT 1 "
        "), product_sales AS ( "
        "    SELECT p.name AS product_name, SUM(sd.quantity) AS total_sold, v.ID AS vendor_ID "
        "    FROM vendor v "
        "    JOIN product p ON p.vendor_ID = v.ID "
        "    JOIN saledetail sd ON sd.UPC = p.UPC "
        "    JOIN sale s ON s.sale_ID = sd.sale_ID "
        "    WHERE s.status = 'completed' "
        "    GROUP BY p.name, v.ID "
        ") "
        "SELECT vs.vendor_ID, ps.product_name, ps.total_sold "
        "FROM vendor_sales vs "
        "JOIN product_sales ps ON vs.vendor_ID = ps.vendor_ID "
        "ORDER BY ps.total_sold DESC;";

    if (mysql_query(conn, query) == 0) {
        printf("\n[Top Vendor: Each Product Supplied and Quantity Sold]\n");
        printResult(mysql_store_result(conn));
    } else {
        fprintf(stderr, "Query-4 error: %s\n", mysql_error(conn));
    }
}

/* ──────────── Query 5 ────────────
   Inventory alerts for items below reorder threshold */
void executeInventoryAlertsQuery(MYSQL *conn) {
    const char *query =
        "SELECT i.store_ID, st.name AS store_name, "
        "       i.UPC, p.name AS product_name, "
        "       i.quantity, p.reorder_threshold "
        "FROM inventory i "
        "JOIN product p ON p.UPC = i.UPC "
        "JOIN store   st ON st.ID = i.store_ID "
        "WHERE i.quantity < p.reorder_threshold "
        "ORDER BY (p.reorder_threshold - i.quantity) DESC;";
    if (mysql_query(conn, query) == 0) {
        printf("\n[Inventory Alert: Below Reorder Threshold]\n");
        printResult(mysql_store_result(conn));
    } else
        fprintf(stderr, "Query-5 error: %s\n", mysql_error(conn));
}

/* ──────────── Query 6 ────────────
   For a selected category, list top-3 products bought together by VIP customers */
void executeVipBundleQuery(MYSQL *conn) {
    char coffee[128];
    printf("Enter category: ");
    if (!fgets(coffee, sizeof(coffee), stdin)) return;
    coffee[strcspn(coffee, "\n")] = 0;

    char query[1024];
    snprintf(query, sizeof(query),
        "WITH vip_coffee_sales AS ( "
        "    SELECT DISTINCT s.sale_ID "
        "    FROM sale s "
        "    JOIN customer c ON c.ID = s.customer_ID "
        "    JOIN saledetail sd ON s.sale_ID = sd.sale_ID "
        "    JOIN product p ON p.UPC = sd.UPC "
        "    WHERE c.vip = 1 "
        "      AND (p.UPC = '%s' OR p.name LIKE '%%%s%%' OR p.category = 'coffee') "
        "), other_products AS ( "
        "    SELECT p2.name AS product_name, COUNT(*) AS times_bought_together "
        "    FROM vip_coffee_sales vcs "
        "    JOIN saledetail sd2 ON sd2.sale_ID = vcs.sale_ID "
        "    JOIN product p2 ON p2.UPC = sd2.UPC "
        "    WHERE p2.name NOT LIKE '%%%s%%' AND p2.category != 'coffee' "
        "    GROUP BY p2.name "
        "    ORDER BY times_bought_together DESC "
        "    LIMIT 10 "
        ") "
        "SELECT * FROM other_products;",
        coffee, coffee, coffee);

    if (mysql_query(conn, query) == 0) {
        printf("\n[VIP Sales: Frequently Bought Together Products]\n");
        printResult(mysql_store_result(conn));
    } else {
        fprintf(stderr, "Query-6 error: %s\n", mysql_error(conn));
    }
}

/* ──────────── Query 7  ────────────
   Compare product variety between the top Franchise and Corporate stores */
void executeFranchiseComparisonQuery(MYSQL *conn) {
    const char *query =
        "WITH product_counts AS ( "
        "    SELECT s.ID AS store_ID, s.name AS store_name, s.ownership_type, COUNT(DISTINCT i.UPC) AS product_variety "
        "    FROM store s "
        "    JOIN inventory i ON i.store_ID = s.ID "
        "    GROUP BY s.ID, s.name, s.ownership_type "
        "), top_franchise AS ( "
        "    SELECT * FROM product_counts "
        "    WHERE ownership_type = 'Franchise' "
        "    ORDER BY product_variety DESC "
        "    LIMIT 1 "
        "), top_corporate AS ( "
        "    SELECT * FROM product_counts "
        "    WHERE ownership_type = 'Corporate' "
        "    ORDER BY product_variety DESC "
        "    LIMIT 1 "
        ") "
        "SELECT * FROM top_franchise "
        "UNION ALL "
        "SELECT * FROM top_corporate;";

    if (mysql_query(conn, query) == 0) {
        printf("\n[Top Product Variety Comparison: Franchise vs. Corporate Store]\n");
        printResult(mysql_store_result(conn));
    } else {
        fprintf(stderr, "Query-7 error: %s\n", mysql_error(conn));
    }
}

/* ──────────── Menu and I/O ──────────── */
void displayMenu() {
    puts("\n-----------  SELECT QUERY TYPES  -----------");
    puts(" 1. TYPE 1  (Product Availability)");
    puts(" 2. TYPE 2  (Top-Selling Items)");
    puts(" 3. TYPE 3  (Store Performance)");
    puts(" 4. TYPE 4  (Vendor Statistics)");
    puts(" 5. TYPE 5  (Inventory Alerts)");
    puts(" 6. TYPE 6  (VIP Category Bundle)");
    puts(" 7. TYPE 7  (Franchise Comparison)");
    puts(" 0. QUIT");
    fputs("Select: ", stdout);
    fflush(stdout);
}

/* Get user's input */
int getUserChoice() {
    char buf[16];
    if (!fgets(buf, sizeof(buf), stdin)) return -1;

    buf[strcspn(buf, "\n")] = 0;  // 개행 문자 제거

    if (!strcmp(buf, "0")) return 0;
    if (!strcmp(buf, "1")) return 1;
    if (!strcmp(buf, "2")) return 2;
    if (!strcmp(buf, "3")) return 3;
    if (!strcmp(buf, "4")) return 4;
    if (!strcmp(buf, "5")) return 5;
    if (!strcmp(buf, "6")) return 6;
    if (!strcmp(buf, "7")) return 7;

    return -1;  // 잘못된 입력
}
