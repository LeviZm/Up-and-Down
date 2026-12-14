PRAGMA foreign_keys = ON;

INSERT INTO BRAND (BRAND_ID, NAME, PHONE, EMAIL) VALUES
    (1, 'TaylorMade', '800-555-0101', 'orders@taylormade.example.com'),
    (2, 'Callaway',   '800-555-0102', 'orders@callaway.example.com'),
    (3, 'Titleist',   '800-555-0103', 'orders@titleist.example.com'),
    (4, 'MaxFli',     '800-555-0104', 'orders@maxfli.example.com'),
    (5, 'FootJoy',    '800-555-0105', 'orders@footjoy.example.com');

INSERT INTO CUSTOMER (CUSTOMER_ID, NAME, PHONE, EMAIL) VALUES
    (1, 'Marcus Bell',   '812-555-0111', 'marcus.bell@example.com'),
    (2, 'Dana Whitfield', '812-555-0112', 'dana.whitfield@example.com'),
    (3, 'Priya Raman',   NULL,           'priya.raman@example.com'),
    (4, 'Tom Okafor',    '812-555-0114', NULL),
    (5, 'Elena Cruz',    '812-555-0115', 'elena.cruz@example.com');

INSERT INTO PART (PART_ID, NAME, TYPE, PRICE, QUANTITY) VALUES
    (1, 'Fujikura Ventus Blue',  'Shaft',   199.99,   6),
    (2, 'Golf Pride MCC',        'Grip',     11.99,  50),
    (3, 'Shafting Epoxy',        'Adhesive',  8.50,  12),
    (4, 'Black Tapered Ferrule', 'Ferrule',   0.75, 100),
    (5, 'Lamkin Crossline',      'Grip',      7.99,  40);

INSERT INTO PRODUCT (PRODUCT_ID, NAME, TYPE, PRICE, CONDITION, QUANTITY_IN_STOCK, BRAND_ID) VALUES
    (1, 'Qi10 Custom Driver',      'Club',    649.99, 'New',  0, 1),
    (2, 'Ai Smoke Custom 7 Iron',  'Club',    189.99, 'New',  0, 2),
    (3, 'Vokey SM9 Demo Wedge',    'Club',     99.99, 'Good', 0, 3),
    (4, 'Tour Golf Balls (Dozen)', 'Balls',    39.99, 'New', 40, 4),
    (5, 'StaSof Golf Glove',       'Apparel',  24.99, 'New', 25, 5);

INSERT INTO FITTING (FITTING_ID, DATE, HEIGHT, REACH, LEG_LENGTH, ARM_SPAN, FITTER_RECOMMENDATION, CUSTOMER_ID) VALUES
    (1, '2026-03-14', 72.00, 34.50, 33.00, 73.00, 'Driver: stiff shaft, midsize grip', 1),
    (2, '2026-04-02', 65.50, 31.00, 29.50, 65.00, 'Irons: regular shaft, 1 degree flat lie', 2),
    (3, '2026-05-20', 63.00, 29.50, 28.00, 62.50, 'Ladies flex shaft, undersize grip', 3),
    (4, '2026-06-11', 75.00, 36.00, 35.00, 76.50, 'Extra stiff shaft, 2 degrees upright lie', 4),
    (5, '2026-09-05', 72.00, 34.50, 33.00, 73.00, 'Refit: regular shaft, midsize grip', 1);

INSERT INTO SALE (SALE_ID, TOTAL, DATE_TIME, PAYMENT_METHOD, CUSTOMER_ID) VALUES
    (1, 649.99, '2026-03-28 14:15:00', 'Credit Card', 1),
    (2, 189.99, '2026-04-18 10:40:00', 'Debit Card',  2),
    (3,  39.99, '2026-05-02 09:05:00', 'Cash',        NULL),
    (4,  99.99, '2026-07-10 16:30:00', 'Cash',        3),
    (5,  24.99, '2026-08-22 12:10:00', 'Credit Card', 4);

INSERT INTO CLUB (CLUB_ID, CLUB_TYPE, BUILD_TYPE, SHAFT, GRIP, FITTING_ID, PRODUCT_ID) VALUES
    (1, 'Driver',       'Custom',   'Fujikura Ventus Blue Stiff', 'Golf Pride MCC Midsize',   1,    1),
    (2, 'Iron',         'Custom',   'True Temper Elevate Regular', 'Golf Pride MCC Standard', 2,    2),
    (3, 'Wedge',        'Standard', 'True Temper Dynamic Gold',   'Lamkin Crossline',         NULL, 3),
    (4, 'Putter',       'Standard', 'Stepped Steel',              'SuperStroke Pistol',       NULL, NULL),
    (5, 'Fairway Wood', 'Standard', 'Mitsubishi Tensei',          'Golf Pride Tour Velvet',   4,    NULL);

-- Priority and discount apply only to clubs the customer bought here (rule 14).
INSERT INTO REPAIR (REPAIR_ID, PRIORITY, DISCOUNT, DATE_TIME, SERVICE_TYPE, CLUB_ID, CUSTOMER_ID) VALUES
    (1, 1, 1, '2026-06-03 11:00:00', 'Shaft Replacement',    1, 1),
    (2, 0, 0, '2026-06-15 08:30:00', 'Regrip',               3, NULL),
    (3, 0, 0, '2026-07-08 13:45:00', 'Lie Angle Adjustment', 4, 5),
    (4, 1, 1, '2026-09-12 15:20:00', 'Regrip',               2, 2),
    (5, 0, 0, '2026-10-01 10:10:00', 'Ferrule Replacement',  5, 4);

INSERT INTO SALE_PRODUCT (SALE_ID, PRODUCT_ID) VALUES
    (1, 1),
    (2, 2),
    (3, 4),
    (4, 3),
    (5, 5);

-- Repair 3 is an adjustment and uses no parts.
INSERT INTO REPAIR_PART (REPAIR_ID, PART_ID) VALUES
    (1, 1),
    (1, 3),
    (2, 5),
    (4, 2),
    (5, 4);
