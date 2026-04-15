
# 편의점 데이터베이스 질의 시스템

본 프로젝트는 C 언어로 구현된 MySQL 기반 편의점 관리 시스템입니다. 프로그램은 MySQL 데이터베이스에 연결하여 총 7가지 분석 및 조회 쿼리를 실행하고, 결과를 콘솔에 보기 좋게 출력합니다.

---

## 📌 주요 기능

프로그램 실행 후 사용자에게 메뉴를 제공하며, 다음과 같은 쿼리를 실행할 수 있습니다:

1. **제품 보유 매장 조회**  
   특정 상품을 보유하고 있는 매장 및 수량 조회

2. **매장별 최다 판매 상품**  
   각 매장에서 가장 많이 팔린 상품 조회

3. **매출 상위 매장 분석**  
   전체 매출 기준 상위 매장 조회

4. **최다 공급 벤더 통계**  
   가장 다양한 제품을 판매한 벤더와 각 제품의 판매량 조회

5. **재고 임계치 경고**  
   재주문 임계치 이하인 상품 조회

6. **VIP 동시 구매 분석**  
   특정 category와 함께 VIP 고객이 자주 구매한 상위 상품 조회

7. **프랜차이즈 vs 직영점 상품 다양성 비교**  
   가장 다양한 상품을 보유한 프랜차이즈 매장과 직영 매장 비교

---

## ⚙️ 환경 설정

### 데이터베이스 사전 준비

- **MySQL 서버**: `store`라는 이름의 데이터베이스가 있어야 합니다.
- **테이블 구성**: `store`, `product`, `inventory`, `sale`, `saledetail`, `customer`, `vendor` 등 테이블이 필요합니다.
- **MySQL Connector/C 6.1** 필요 (헤더 및 라이브러리 포함)

### DB 접속 정보 (main.c 내부에 정의됨)

```c
const char *server   = "127.0.0.1";
const char *user     = "root";
const char *password = "1234";
const char *database = "store";
```

※ 사용자 환경에 맞게 수정해야 합니다.

---

## 🛠️ 빌드 및 실행 방법

### Visual Studio Code 사용

**실행에 앞서 먼저 설정하셔야 할 두 가지 필수사항이 있습니다!**

**1. main.exe 파일이 있는 디렉토리에 `.vscode` 폴더를 만들고, `.vscode` 안에 다음 파일이 반드시 존재해야 합니다:**

- `c_cpp_properties.json`: 헤더 파일을 include하기 위한 path 설정


해당 파일은 `ctrl + shift + P`이후, `C/C++: Edit Configurations (JSON)`을 실행하여 만들 수 있습니다.

이 때, 파일 안에 "includePath"에 `mysql.h` 파일이 존재하는 디렉토리의 경로를 추가해주셔야 합니다.

```bash
ex> "includePath": [
                "${workspaceFolder}/**",
                "C:/Program Files/MySQL/MySQL Connector C 6.1/include"
            ]
```
제 경우 `mysql.h` 헤더 파일이 `include` 디렉토리에 있었지만, OS에 따라서 달라질 수 있으니 꼭 직접 확인해주셔야 합니다!

**2. main.exe 파일이 있는 디렉토리에 `libmysql.dll` 파일이 있어야 합니다:**

MySQL Connector C 6.1를 설치하셨다면 해당 파일은 MySQL Connector C 6.1이 설치된 디렉토리 안 `lib` 디렉토리 안에 있습니다.

이 파일을 복사해 main.exe 파일이 있는 디렉토리에 꼭 옮겨주셔야 제대로 compile이 됩니다.

**추가로, 이 부분은 필수 사항은 아니지만 `tasks.json`파일을 만드셔서 `ctrl + shift + B`로 편하게 compile 하시는 것을 권장해드립니다.**

이 파일은 빌드 및 실행을 자동화해주는 스크립트로, 터미널에서 실행할 필요 없이 단축키로 실행하실 수 있습니다.
이 파일 또한 앞서 만드신 `.vscode` 디렉토리 안에서 만드셔서 아래의 코드를 붙여넣어 주시면 됩니다.

```bash
{
  "version": "2.0.0",
  "tasks": [
    {
      "label": "Build main.c with MySQL",
      "type": "shell",
      "command": "gcc",
      "args": [
        "-o",
        "main.exe",
        "main.c",
        "-I\"C:/Program Files/MySQL/MySQL Connector C 6.1/include\"",
        "-L\"C:/Program Files/MySQL/MySQL Connector C 6.1/lib\"",
        "-lmysql"  // 또는 libmysql.lib 직접 지정 가능
      ],
      "group": {
        "kind": "build",
        "isDefault": true
      },
      "problemMatcher": [],
      "detail": "Compile main.c using gcc with MySQL client library"
    },
    {
      "label": "Run main.exe",
      "type": "shell",
      "command": "./main.exe",
      "dependsOn": "Build main.c with MySQL",
      "problemMatcher": [],
      "group": "test"
    }
  ]
}
```

### 위 설정을 완료하신 후, 터미널에서 compile하는 방법 (Windows 기준)

```bash
//compile
C:\Users>gcc main.c -o main -I"C:/Program Files/MySQL/MySQL Connector C 6.1/include" -L"C:/Program Files/MySQL/MySQL Connector C 6.1/lib" -lmysql

//execute
C:\Users>./main.exe

or 

C:\Users>main.exe
```

**만약 `tasks.json` 파일을 만드셨다면 `ctrl + shift + B`로 compile 하신 후, 위와 같은 방법으로 `main.exe`를 터미널에서 실행시키시면 됩니다.**

---

## 🖥️ 프로그램 사용법

실행 시 다음과 같은 메뉴가 표시됩니다:

```
-----------  SELECT QUERY TYPES  -----------
 1. TYPE 1  (Product Availability)
 2. TYPE 2  (Top-Selling Items)
 3. TYPE 3  (Store Performance)
 4. TYPE 4  (Vendor Statistics)
 5. TYPE 5  (Inventory Alerts)
 6. TYPE 6  (VIP Category Bundle)
 7. TYPE 7  (Franchise Comparison)
 0. QUIT
Select: 
```

각 번호를 입력하면 해당 쿼리를 실행하며, 일부 쿼리는 제품명이나 카테고리 등의 추가 입력을 요구합니다.

---

## 🔍 구현 구성요소 설명

- `main.c`는 전체 로직을 담당합니다.
- `MYSQL *conn`: DB 연결을 위한 핸들입니다.
- `printResult()`: 쿼리 결과를 표 형태로 출력합니다.
- `executeXXXQuery()`: 각각의 쿼리를 실행하는 함수 7개 존재
- `displayMenu()` / `getUserChoice()`: 메뉴 출력 및 사용자 입력 처리
- 메뉴 루프 구조로 되어 있어 사용자가 종료 명령을 내릴 때까지 반복

---

## 🧪 실행 예시

아래는 프로그램을 실행한 후 `"TYPE 1  (Product Availability)"`를 선택하고 `"aisiseu 8.0"`라는 상품명을 입력했을 때의 예시입니다:

```
-----------  SELECT QUERY TYPES  -----------
 1. TYPE 1  (Product Availability)
 2. TYPE 2  (Top-Selling Items)
 3. TYPE 3  (Store Performance)
 4. TYPE 4  (Vendor Statistics)
 5. TYPE 5  (Inventory Alerts)
 6. TYPE 6  (VIP Category Bundle)
 7. TYPE 7  (Franchise Comparison)
 0. QUIT
Select: 1
Enter the product name: aisiseu 8.0

[Stores Carrying "aisiseu 8.0"]
|store_ID                    |store_name                  |UPC                         |product_name                |quantity
--------------------------------------------------------------------------------------------------------------------------------------------
|S161                        |GS bukgu61jeom              |P01007                      |aisiseu 8.0                 |160
|S172                        |GS bukgu72jeom              |P01007                      |aisiseu 8.0                 |115

```

※ 출력 내용은 데이터베이스에 등록된 정보에 따라 달라질 수 있습니다.

## ✅ 참고 사항

- 쿼리는 모두 SQL 표준 문법을 기반으로 하고 있습니다.