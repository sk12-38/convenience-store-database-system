# Project 2: SQL Implementation and Query Application

This project implements the convenience store database from Project1 as a relational database and connects it to a C-based query application.

The implementation includes a normalized MySQL schema, manually created convenience store sample data, logical and physical schema diagrams, and an interactive console program that runs predefined SQL query types.

## What Changed from Project 1

- The store address was separated into more detailed address fields.
- Vendor contact information was normalized into a separate contact person relation.
- Vendor employees were modeled as a separate entity.
- Customers were added and linked to sales transactions.
- Order deadlines were added.
- Store-vendor contracts were extended with start and end dates.
- The final schema was checked through BCNF-style normalization reasoning.

## Database Components

| Path | Description |
| --- | --- |
| `database/schema.sql` | MySQL DDL for tables, constraints, foreign keys, triggers, and indexes. |
| `database/sample_data.sql` | Manually created convenience store sample data used to test the database and query program. |
| `docs/logical_schema.png` | Logical schema diagram. |
| `docs/physical_schema.png` | Physical schema diagram. |
| `docs/project2_report.pdf` | Project2 report covering schema mapping, normalization, SQL implementation, and application logic. |
| `src/main.c` | C program using MySQL Connector/C to run query menu types. |
| `src/README_original.md` | Original submitted README for the C query application. |

## Main Tables

- `owner`
- `contact_person`
- `vendor`
- `employee`
- `store`
- `customer`
- `product`
- `orders`
- `orderdetail`
- `sale`
- `handleorder`
- `contract`
- `inventory`
- `saledetail`

## Query Application

The C program provides an interactive menu for seven query types:

| Type | Query |
| --- | --- |
| 1 | Product availability by store |
| 2 | Top-selling product per store |
| 3 | Store performance by revenue |
| 4 | Vendor supply and sales statistics |
| 5 | Inventory alerts below reorder threshold |
| 6 | VIP customer bundle analysis |
| 7 | Franchise vs. corporate store product variety comparison |

## How to Run

Create a MySQL database named `store`, then load the schema and sample data:

```sql
CREATE DATABASE store;
USE store;
SOURCE database/schema.sql;
SOURCE database/sample_data.sql;
```

Update the MySQL connection settings in `src/main.c` if needed:

```c
const char *server   = "localhost";
const char *user     = "root";
const char *password = "1234";
const char *database = "store";
```

Compile with MySQL Connector/C. Example for Windows:

```powershell
gcc src/main.c -o store_query_app.exe `
  -I"C:/Program Files/MySQL/MySQL Connector C 6.1/include" `
  -L"C:/Program Files/MySQL/MySQL Connector C 6.1/lib" `
  -lmysql
```

Run the program:

```powershell
.\store_query_app.exe
```

Depending on your environment, `libmysql.dll` may need to be available in the executable directory or included in the system `PATH`.
