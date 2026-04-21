# Convenience Store Database System

## 한국어

이 저장소는 편의점 유통 및 판매 도메인을 기반으로 한 데이터베이스 시스템 과제 2개를 정리한 프로젝트입니다. 첫 번째 프로젝트는 ER model을 이용한 개념적 데이터베이스 설계에 초점을 두고, 두 번째 프로젝트는 이를 정규화된 관계형 schema, SQL 구현, 직접 작성한 sample data, MySQL과 연결되는 C 기반 query application으로 확장합니다.

### 프로젝트 개요

| 프로젝트 | 설명 |
| --- | --- |
| `project1_erd_design` | 편의점 유통 시스템의 점포, 상품, 공급업체, 주문, 재고, 판매를 포함하는 ERD 설계 프로젝트 |
| `project2_sql_application` | MySQL schema 구현, sample data, 논리/물리 schema diagram, 분석 SQL query를 실행하는 C program |

### 주요 주제

- ER diagram을 이용한 개념적 데이터베이스 모델링
- 편의점 유통 도메인의 entity와 relationship 설계
- ER model에서 relational model로의 논리 schema mapping
- BCNF 정규화와 decomposition
- Primary key, foreign key, check, trigger, index를 포함한 MySQL table 생성
- 편의점 운영 상황을 반영한 sample data 작성
- MySQL Connector/C를 이용한 C application 개발
- 재고, 판매, 공급업체, VIP 고객, 점포 비교 분석 SQL query

### 참고

- 제출 zip 파일과 관련 없는 강의 자료는 포함하지 않았습니다.
- SQL 및 C 파일은 최종 제출 Project2 파일을 기준으로 정리했습니다.
- C program의 `src/main.c`에는 로컬 MySQL 연결 설정이 포함되어 있으므로, 다른 환경에서 실행할 때는 수정이 필요합니다.

## English

This repository organizes two database systems course projects based on a convenience store distribution and sales domain. The first project focuses on conceptual database design through an ER model. The second project extends the design into a normalized relational schema, SQL implementation, manually created sample data, and a C-based query application connected to MySQL.

### Project Overview

| Project | Description |
| --- | --- |
| `project1_erd_design` | ERD design for a convenience store distribution system covering stores, products, vendors, orders, inventory, and sales |
| `project2_sql_application` | MySQL schema implementation, sample data, logical/physical schema diagrams, and a C program that executes analytical SQL queries |

### Main Topics

- Conceptual database modeling with ER diagrams
- Entity and relationship design for a retail distribution domain
- Logical schema mapping from ER model to relational model
- BCNF normalization and decomposition
- MySQL table creation with primary keys, foreign keys, checks, triggers, and indexes
- Manually created sample data for convenience store operations
- C application development with MySQL Connector/C
- SQL queries for inventory, sales, vendor, VIP customer, and store comparison analysis

### Notes

- Submission zip files and unrelated course materials are not included.
- The SQL and C files are organized from the final submitted Project2 files.
- The C program contains local MySQL connection settings in `src/main.c`; update them before running in a different environment.
