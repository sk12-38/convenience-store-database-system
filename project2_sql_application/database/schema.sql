-- drop table owner;
-- drop table contact_person;
-- drop table vendor;
-- drop table employee;
-- drop table store;
-- drop table customer;
-- drop table orderdetail;
-- drop table product;
-- drop table orders;
-- drop table sale;
-- drop table handleorder;
-- drop table contract;
-- drop table inventory;
-- drop table saledetail;

CREATE TABLE owner (
  ID CHAR(10),
  name VARCHAR(100) NOT NULL,
  phone_number VARCHAR(20) NOT NULL CHECK (CHAR_LENGTH(phone_number) >= 12),
  PRIMARY KEY (ID)
);

CREATE TABLE contact_person (
  ID CHAR(10),
  name VARCHAR(100) NOT NULL,
  phone_number VARCHAR(20) NOT NULL CHECK (CHAR_LENGTH(phone_number) >= 12),
  PRIMARY KEY (ID)
);

CREATE TABLE vendor (
  ID CHAR(10),
  vendor_name VARCHAR(100) NOT NULL,
  contact_person_ID CHAR(10),
  PRIMARY KEY (ID),
  FOREIGN KEY (contact_person_ID) REFERENCES contact_person(ID)
    ON DELETE SET NULL -- 담당자 삭제 시 연결만 해제
);

CREATE TABLE employee (
  employee_ID CHAR(10),
  vendor_ID CHAR(10) NOT NULL,
  name VARCHAR(100) NOT NULL,
  phone_number VARCHAR(20) NOT NULL CHECK (CHAR_LENGTH(phone_number) >= 12),
  PRIMARY KEY (employee_ID),
  FOREIGN KEY (vendor_ID) REFERENCES vendor(ID)
    ON DELETE CASCADE -- 공급사가 삭제되면 해당 공급사의 직원도 삭제
);

CREATE TABLE store (
  ID CHAR(10),
  name VARCHAR(100) NOT NULL,
  sido VARCHAR(50) NOT NULL COMMENT '시/도',
  sigungu VARCHAR(50) NOT NULL COMMENT '시/군/구',
  eup_myeon_dong VARCHAR(50) NOT NULL COMMENT '읍/면/동', 
  ri VARCHAR(50) COMMENT '리',
  road_name VARCHAR(100) NOT NULL COMMENT '도로번',
  building_number VARCHAR(20) NOT NULL COMMENT '건물번호',
  detail VARCHAR(100) NOT NULL,
  open TIME NOT NULL, 
  close TIME NOT NULL,
  owner_ID CHAR(10), -- 잠시 점주가 비어있을 수 있다..?? 일단 NULL 허용
  ownership_type VARCHAR(50) NOT NULL,
  PRIMARY KEY (ID),
  FOREIGN KEY (owner_ID) REFERENCES owner(ID)
    ON DELETE SET NULL -- 점주 삭제 시 매장 정보는 유지하고 owner_ID만 NULL로
);

CREATE TABLE customer (
  ID CHAR(10),
  name VARCHAR(100) NOT NULL,
  vip BOOLEAN NOT NULL,
  PRIMARY KEY (ID)
);

CREATE TABLE product (
  UPC CHAR(20),
  vendor_ID CHAR(10),
  name VARCHAR(100) NOT NULL,
  brand VARCHAR(50) NOT NULL,
  category VARCHAR(50) NOT NULL,
  price INT NOT NULL CHECK (price > 0),
  reorder_threshold INT CHECK (reorder_threshold > 0),
  PRIMARY KEY (UPC),
  FOREIGN KEY (vendor_ID) REFERENCES vendor(ID)
    ON DELETE SET NULL -- 공급사 삭제 시 관련 데이터도 함께 삭제, 하지만 과거에 해당 공급사가 공급했다는 것을 저장해두고 싶다.
);

CREATE TABLE orders (
  order_ID CHAR(10),
  store_ID CHAR(10) NOT NULL,
  date DATE NOT NULL,
  deadline DATETIME NOT NULL,
  PRIMARY KEY (order_ID),
  FOREIGN KEY (store_ID) REFERENCES store(ID)
    ON DELETE CASCADE -- 매장 삭제 시 관련 데이터도 함께 삭제, 하지만 데이터는 모아두고 싶다.
);

CREATE TABLE orderdetail (
  order_ID CHAR(10) NOT NULL,
  UPC CHAR(20) NOT NULL,
  quantity INT NOT NULL CHECK (quantity > 0),
  unit_cost INT CHECK (unit_cost > 0),
  PRIMARY KEY (order_ID, UPC),
  FOREIGN KEY (order_ID) REFERENCES orders(order_ID)
    ON DELETE CASCADE, -- 주문 삭제 시 상세 주문도 함께 삭제.
  FOREIGN KEY (UPC) REFERENCES product(UPC)
    ON DELETE CASCADE -- 지금은 상품 주문을 한 상품씩 한다는 가정이므로 상품 삭제 시 해당 항목도 삭제.
);

CREATE TABLE sale (
  sale_ID CHAR(10),
  store_ID CHAR(10) NOT NULL,
  customer_ID CHAR(10) NOT NULL,
  timestamp DATETIME NOT NULL,
  payment_method VARCHAR(14) NOT NULL,
  status VARCHAR(9) NOT NULL,
  PRIMARY KEY (sale_ID),
  FOREIGN KEY (store_ID) REFERENCES store(ID)
    ON DELETE CASCADE, -- 매장 삭제 시 관련 데이터도 함께 삭제, 하지만 데이터는 모아두고 싶다.
  FOREIGN KEY (customer_ID) REFERENCES customer(ID), -- customer가 삭제될 일은 없다.
  CHECK (payment_method IN ('cash', 'card', 'bank_transfer')),
  CHECK (status IN ('completed', 'cancelled'))
);

CREATE TABLE handleorder (
  employee_ID CHAR(10) NOT NULL,
  order_ID CHAR(10) NOT NULL,
  timestamp DATETIME NOT NULL, -- product가 배달되었을 때를 의미하므로 NOT NULL, 만약 그냥 담당하는 것으로 가정했다면 NOT NULL을 빼야 한다.
  PRIMARY KEY (employee_ID, order_ID),
  FOREIGN KEY (employee_ID) REFERENCES employee(employee_ID)
    ON DELETE CASCADE, -- 직원 삭제 시 담당 처리 기록도 삭제, 하지만 해당 직원이 납품했다는 것을 저장하고는 싶다.
  FOREIGN KEY (order_ID) REFERENCES orders(order_ID)
    ON DELETE CASCADE -- Order가 사라지면 담당한 기록 필요 없음.
);

CREATE TABLE contract (
  store_ID CHAR(10) NOT NULL,
  vendor_ID CHAR(10) NOT NULL,
  start_date DATE NOT NULL,
  end_date DATE NOT NULL,
  PRIMARY KEY (store_ID, vendor_ID),
  FOREIGN KEY (store_ID) REFERENCES store(ID)
    ON DELETE CASCADE, -- 매장 삭제 시 관련 데이터도 함께 삭제, 하지만 폐점 점의 데이터는 모아두고 싶다.
  FOREIGN KEY (vendor_ID) REFERENCES vendor(ID)
    ON DELETE CASCADE -- 공급사 삭제 시 관련 데이터도 함께 삭제, 하지만 과거에 해당 공급사와 계약했다는 데이터는 모아두고 싶다.
);

CREATE TABLE inventory (
  store_ID CHAR(10) NOT NULL,
  UPC CHAR(20) NOT NULL,
  quantity INT CHECK (quantity >= 0),
  PRIMARY KEY (store_ID, UPC),
  FOREIGN KEY (store_ID) REFERENCES store(ID)
    ON DELETE CASCADE, -- 매장 삭제 시 재고 삭제.
  FOREIGN KEY (UPC) REFERENCES product(UPC)
    ON DELETE CASCADE -- 상품 삭제되면 재고 기록할 필요 없음.
);

CREATE TABLE saledetail (
  sale_ID CHAR(10) NOT NULL,
  UPC CHAR(20) NOT NULL,
  quantity INT CHECK (quantity >= 0),
  discount_rate DECIMAL(5,2) CHECK (discount_rate BETWEEN 0 AND 100), -- 할인율은 보통 %로 표현하므로 0과 100 사이로 설정. 나중에 가격을 구할 때 신경써야 함.
  PRIMARY KEY (sale_ID, UPC),
  FOREIGN KEY (sale_ID) REFERENCES sale(sale_ID)
    ON DELETE CASCADE, -- 판매 삭제 시 상세 판매도 함께 삭제.
  FOREIGN KEY (UPC) REFERENCES product(UPC)
    ON DELETE RESTRICT -- 상품은 삭제되지 않는다고 가정.
);

-- Triggers for business rule enforcement

DELIMITER //
-- Trigger: Restore inventory and update order details when a completed sale is cancelled
CREATE TRIGGER trg_restore_inventory_after_cancel
AFTER UPDATE ON sale
FOR EACH ROW
BEGIN
  IF NEW.status = 'cancelled' AND OLD.status = 'completed' THEN
    -- restore inventory
    UPDATE inventory i
    JOIN saledetail sd ON sd.sale_ID = NEW.sale_ID AND i.UPC = sd.UPC AND i.store_ID = NEW.store_ID
    SET i.quantity = i.quantity + sd.quantity;

    -- adjust order detail
    UPDATE orderdetail od
    JOIN saledetail sd ON od.UPC = sd.UPC AND od.order_ID = NEW.sale_ID
    SET od.quantity = od.quantity - sd.quantity
    WHERE sd.sale_ID = NEW.sale_ID;
  END IF;
END;
//

-- Trigger: Decrease inventory when a new sale detail is recorded (product sold)
CREATE TRIGGER trg_decrease_inventory_after_sale
AFTER INSERT ON saledetail
FOR EACH ROW
BEGIN
  UPDATE inventory
  SET quantity = quantity - NEW.quantity
  WHERE store_ID = (SELECT store_ID FROM sale WHERE sale_ID = NEW.sale_ID)
    AND UPC = NEW.UPC;
END;
//

-- Trigger: Prevent inventory quantity from dropping below zero
CREATE TRIGGER trg_prevent_negative_inventory
BEFORE UPDATE ON inventory
FOR EACH ROW
BEGIN
  IF NEW.quantity < 0 THEN
    SIGNAL SQLSTATE '45000'
      SET MESSAGE_TEXT = 'inventory cannot be negative';
  END IF;
END;
//
DELIMITER ;

-- Indexes for performance optimization

CREATE INDEX idx_saledetail_upc ON saledetail (UPC);                -- 1. 특정 상품(UPC)의 판매 상세 내역을 빠르게 조회하기 위한 인덱스
CREATE INDEX idx_orderdetail_upc ON orderdetail (UPC);              -- 2. 특정 상품(UPC)의 주문 상세 내역을 빠르게 조회하기 위한 인덱스
CREATE INDEX idx_contract_end_date ON contract (end_date);          -- 3. 계약 종료일을 기준으로 만료 임박 계약을 조회하거나 정렬하기 위한 인덱스
CREATE INDEX idx_handleorder_timestamp ON handleorder (timestamp);  -- 4. 주문 처리 시간(timestamp)을 기준으로 처리 내역을 정렬하거나 필터링할 때 사용
CREATE INDEX idx_product_vendor ON product (vendor_ID);             -- 5. 특정 공급사(vendor_ID)가 공급하는 상품을 조회할 때 사용
CREATE INDEX idx_sale_store_time ON sale (store_ID, timestamp);     -- 6. 매장의 판매 내역을 시간순(timestamp)으로 빠르게 조회할 수 있도록 돕는 복합 인덱스
CREATE INDEX idx_store_location ON store (sido, sigungu, eup_myeon_dong); -- 7. 매장의 행정 구역(시도, 시군구, 읍면동)을 기준으로 지역별 매장 검색 시 사용
CREATE INDEX idx_order_date ON orders (date);                      -- 8. 날짜(date) 기준으로 주문을 검색하거나 정렬할 때 유용한 인덱스
CREATE INDEX idx_sale_timestamp ON sale (timestamp);                -- 9. 전체 판매 내역을 시간(timestamp) 기준으로 조회하거나 분석할 때 사용
CREATE INDEX idx_product_category ON product (category);            -- 10. 상품을 카테고리(category)별로 분류하거나 검색할 때 사용하는 인덱스
CREATE INDEX idx_inventory_quantity ON inventory (quantity);        -- 11. 재고량(quantity)이 부족하거나 특정 조건 이하인 상품을 필터링할 때 사용하는 인덱스
CREATE INDEX idx_employee_vendor ON employee (vendor_ID);           -- 12. 공급사별로 소속된 직원을 빠르게 조회할 수 있도록 하는 인덱스
