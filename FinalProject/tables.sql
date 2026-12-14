PRAGMA foreign_keys = ON;

CREATE TABLE BRAND (
    BRAND_ID INTEGER NOT NULL PRIMARY KEY,
    NAME     TEXT    NOT NULL UNIQUE,
    PHONE    TEXT,
    EMAIL    TEXT
);

-- Rule 11: a customer needs a name and a phone number or an email address.
CREATE TABLE CUSTOMER (
    CUSTOMER_ID INTEGER NOT NULL PRIMARY KEY,
    NAME        TEXT    NOT NULL,
    PHONE       TEXT    UNIQUE,
    EMAIL       TEXT    UNIQUE,
    CHECK (PHONE IS NOT NULL OR EMAIL IS NOT NULL)
);

CREATE TABLE PART (
    PART_ID  INTEGER       NOT NULL PRIMARY KEY,
    NAME     TEXT          NOT NULL,
    TYPE     TEXT          NOT NULL,
    PRICE    DECIMAL(10,2) NOT NULL CHECK (PRICE >= 0),
    QUANTITY INTEGER       NOT NULL CHECK (QUANTITY >= 0)
);

-- Rule 1: every product belongs to exactly one brand.
-- Rule 7: CONDITION is 'New' for new items, or a rating for used items.
CREATE TABLE PRODUCT (
    PRODUCT_ID        INTEGER       NOT NULL PRIMARY KEY,
    NAME              TEXT          NOT NULL,
    TYPE              TEXT          NOT NULL,
    PRICE             DECIMAL(10,2) NOT NULL CHECK (PRICE >= 0),
    CONDITION         TEXT          NOT NULL
        CHECK (CONDITION IN ('New', 'Like New', 'Good', 'Fair', 'Poor')),
    QUANTITY_IN_STOCK INTEGER       NOT NULL CHECK (QUANTITY_IN_STOCK >= 0),
    BRAND_ID          INTEGER       NOT NULL,
    FOREIGN KEY (BRAND_ID) REFERENCES BRAND (BRAND_ID)
);

-- Rules 8 and 10: each fitting has one customer, a date and measurements (inches).
CREATE TABLE FITTING (
    FITTING_ID            INTEGER      NOT NULL PRIMARY KEY,
    DATE                  DATE         NOT NULL,
    HEIGHT                DECIMAL(5,2) NOT NULL CHECK (HEIGHT > 0),
    REACH                 DECIMAL(5,2) NOT NULL CHECK (REACH > 0),
    LEG_LENGTH            DECIMAL(5,2) NOT NULL CHECK (LEG_LENGTH > 0),
    ARM_SPAN              DECIMAL(5,2) NOT NULL CHECK (ARM_SPAN > 0),
    FITTER_RECOMMENDATION TEXT,
    CUSTOMER_ID           INTEGER      NOT NULL,
    FOREIGN KEY (CUSTOMER_ID) REFERENCES CUSTOMER (CUSTOMER_ID)
);

-- Rule 4: a sale does not need a customer.
CREATE TABLE SALE (
    SALE_ID        INTEGER       NOT NULL PRIMARY KEY,
    TOTAL          DECIMAL(10,2) NOT NULL CHECK (TOTAL >= 0),
    DATE_TIME      DATETIME      NOT NULL,
    PAYMENT_METHOD TEXT          NOT NULL,
    CUSTOMER_ID    INTEGER,
    FOREIGN KEY (CUSTOMER_ID) REFERENCES CUSTOMER (CUSTOMER_ID)
);

-- Rules 15 and 17: a club is standard or custom; custom clubs need a fitting; standard may have one.
-- PRODUCT_ID is null for a club bought at another store.
CREATE TABLE CLUB (
    CLUB_ID    INTEGER NOT NULL PRIMARY KEY,
    CLUB_TYPE  TEXT    NOT NULL
        CHECK (CLUB_TYPE IN ('Driver', 'Fairway Wood', 'Hybrid', 'Iron', 'Wedge', 'Putter')),
    BUILD_TYPE TEXT    NOT NULL CHECK (BUILD_TYPE IN ('Standard', 'Custom')),
    SHAFT      TEXT,
    GRIP       TEXT,
    FITTING_ID INTEGER,
    PRODUCT_ID INTEGER UNIQUE,
    CHECK (BUILD_TYPE <> 'Custom' OR FITTING_ID IS NOT NULL),
    FOREIGN KEY (FITTING_ID) REFERENCES FITTING (FITTING_ID),
    FOREIGN KEY (PRODUCT_ID) REFERENCES PRODUCT (PRODUCT_ID)
);

-- Rules 3 and 5: CUSTOMER_ID is null for an internal repair on a shop demo club.
CREATE TABLE REPAIR (
    REPAIR_ID    INTEGER  NOT NULL PRIMARY KEY,
    PRIORITY     BOOLEAN  NOT NULL DEFAULT 0 CHECK (PRIORITY IN (0, 1)),
    DISCOUNT     BOOLEAN  NOT NULL DEFAULT 0 CHECK (DISCOUNT IN (0, 1)),
    DATE_TIME    DATETIME NOT NULL,
    SERVICE_TYPE TEXT     NOT NULL,
    CLUB_ID      INTEGER  NOT NULL,
    CUSTOMER_ID  INTEGER,
    FOREIGN KEY (CLUB_ID) REFERENCES CLUB (CLUB_ID),
    FOREIGN KEY (CUSTOMER_ID) REFERENCES CUSTOMER (CUSTOMER_ID)
);

-- Rules 12 and 13: many-to-many between sales and products.
CREATE TABLE SALE_PRODUCT (
    SALE_ID    INTEGER NOT NULL,
    PRODUCT_ID INTEGER NOT NULL,
    PRIMARY KEY (SALE_ID, PRODUCT_ID),
    FOREIGN KEY (SALE_ID) REFERENCES SALE (SALE_ID),
    FOREIGN KEY (PRODUCT_ID) REFERENCES PRODUCT (PRODUCT_ID)
);

-- Rule 6: many-to-many between repairs and parts.
CREATE TABLE REPAIR_PART (
    REPAIR_ID INTEGER NOT NULL,
    PART_ID   INTEGER NOT NULL,
    PRIMARY KEY (REPAIR_ID, PART_ID),
    FOREIGN KEY (REPAIR_ID) REFERENCES REPAIR (REPAIR_ID),
    FOREIGN KEY (PART_ID) REFERENCES PART (PART_ID)
);
