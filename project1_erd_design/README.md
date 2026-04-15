# Project 1: ERD Design

This project designs an entity-relationship model for a convenience store distribution system.

The system models how convenience stores sell products, manage inventory, place orders to vendors, and record sales transactions.

## Scope

The ERD covers the following core entities:

- `Store`: store identity, address, operating hours, owner information, and ownership type
- `Product`: UPC, product name, brand, category, price, and reorder threshold
- `Vendor`: supplier information
- `Order`: purchase orders created by stores
- `Sale`: sales transactions recorded at stores

The design also includes relationship sets such as:

- `Inventory`: product quantities held by each store
- `OrderDetail`: product-level details for each order
- `SaleDetail`: product-level details for each sale
- `Contract`: supply relationships between stores and vendors
- `HandleOrder`: vendor-side order handling

## Diagram

![Convenience Store ERD](diagrams/convenience_store_erd.png)

## Files

| Path | Description |
| --- | --- |
| `diagrams/convenience_store_erd.png` | Final ERD image submitted for Project1. |
| `docs/project1_erd_report.pdf` | Project1 report explaining entities, relationships, cardinalities, and example queries. |

## Example Questions Supported by the Design

- Which stores currently hold a specific product and how many units do they have?
- Which product sold the most during a recent period?
- Which store generated the highest revenue in a quarter?
- Which products are below their reorder threshold?
- Which products are frequently purchased together with coffee?
- Which franchise store has the widest product variety?
