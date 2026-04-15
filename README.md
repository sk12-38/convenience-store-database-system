# Convenience Store Database System

This repository organizes two database systems course projects based on a convenience store distribution and sales domain.

The first project focuses on conceptual database design through an ER model. The second project extends the design into a normalized relational schema, SQL implementation, manually created convenience store sample data, and a C-based query application connected to MySQL.

## Project Overview

| Project | Description |
| --- | --- |
| `project1_erd_design` | ERD design for a convenience store distribution system covering stores, products, vendors, orders, inventory, and sales. |
| `project2_sql_application` | MySQL schema implementation, sample data, logical/physical schema diagrams, and a C program that executes analytical SQL queries. |

## Repository Structure

```text
convenience-store-database-system/
├─ project1_erd_design/
│  ├─ README.md
│  ├─ diagrams/
│  │  └─ convenience_store_erd.png
│  └─ docs/
│     └─ project1_erd_report.pdf
├─ project2_sql_application/
│  ├─ README.md
│  ├─ database/
│  │  ├─ schema.sql
│  │  └─ sample_data.sql
│  ├─ docs/
│  │  ├─ logical_schema.png
│  │  ├─ physical_schema.png
│  │  └─ project2_report.pdf
│  └─ src/
│     ├─ main.c
│     └─ README_original.md
├─ .gitattributes
├─ .gitignore
└─ README.md
```

## Main Topics

- Conceptual database modeling with ER diagrams
- Entity and relationship design for a retail distribution domain
- Logical schema mapping from ER model to relational model
- BCNF normalization and decomposition
- MySQL table creation with primary keys, foreign keys, checks, triggers, and indexes
- Manually created sample data for convenience store operations
- C application development with MySQL Connector/C
- SQL queries for inventory, sales, vendor, VIP customer, and store comparison analysis

## Notes

- Submission zip files and unrelated course materials are not included.
- The SQL and C files are organized from the final submitted Project2 files.
- The C program contains local MySQL connection settings in `src/main.c`; update them before running in a different environment.
