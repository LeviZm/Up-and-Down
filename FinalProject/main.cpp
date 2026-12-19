/* Program name: main.cpp
 * Author: Levi Melangton
 * Date last updated: 12/16/2026
 * Purpose: Demonstrate the usage of a database with a menu based program based on
 * my chosen business: A golf retail store named "Up and Down Golf"
 */

#include <algorithm>
#include <iostream>
#include <iomanip>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

#include "Database.h"

// CMakeLists.txt sets GOLF_DB_PATH to the full path of golf.db when building.
// This fallback is only used if it isn't set (e.g. an editor checking this file by itself).
#ifndef GOLF_DB_PATH
#define GOLF_DB_PATH "golf.db"
#endif

// ---------- Input Helper Functions ----------

// Remove spaces and tabs from both ends of a string
std::string trim(const std::string& text) {
    const std::string blanks = " \t";
    size_t first = text.find_first_not_of(blanks);
    size_t last = text.find_last_not_of(blanks);
    return (first == std::string::npos) ? "" : text.substr(first, last - first + 1);
}

// Ask until the user types a whole number, then return it
// Throws std::runtime_error only if input ends (Ctrl+D on Mac/Linux / Ctrl+Z on Windows).
int askInt(const std::string& prompt) {
    while (true) {
        // Get user input and end if input ends
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) {
            throw std::runtime_error("Input ended.");
        }

        std::string trimLine = trim(line);

        try { // Convert the string to int
            size_t used = 0;
            int value = std::stoi(trimLine, &used);
            // Strictly accept int values
            if (used != trimLine.size()) {
                throw std::invalid_argument("extra characters");
            }
            return value;
        } catch (const std::exception&) {
            std::cout << "Please enter a whole number.\n";
        }
    }
}

// Ask for text. If required, keep asking until something is typed.
// If not required, a blank answer returns std::nullopt, which is stored as NULL.
Value askText(const std::string& prompt, bool required) {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) {
            throw std::runtime_error("Input ended.");
        }
        line = trim(line);
        if (!line.empty()) {
            return line;
        }
        if (!required) {
            return std::nullopt;
        }
        std::cout << "This field is required.\n";
    }
}

// Ask for a whole number that may be left blank (blank returns std::nullopt)
Value askOptionalInt(const std::string& prompt) {
    while (true) {
        Value text = askText(prompt, false);
        if (!text) {
            return std::nullopt;
        }
        try {
            size_t used = 0;
            std::stoi(*text, &used);
            if (used == text->size()) {
                return text;
            }
        } catch (const std::exception&) {
            // Not a number: fall through to the message below
        }
        std::cout << "Please enter a whole number, or leave it blank.\n";
    }
}

// Ask until the user types a whole number that is 0 or more
int askCount(const std::string& prompt) {
    while (true) {
        int number = askInt(prompt);
        if (number >= 0) {
            return number;
        }
        std::cout << "Please enter 0 or more.\n";
    }
}

// Ask until the user types a price such as 24.99. Returned as text for the database.
std::string askPrice(const std::string& prompt) {
    while (true) {
        Value text = askText(prompt, true);
        try {
            size_t used = 0;
            double amount = std::stod(*text, &used);
            // The comparison also rejects nan, and the upper limit rejects inf
            if (used != text->size() || !(amount >= 0 && amount < 1e7)) {
                throw std::invalid_argument("bad price");
            }
            return *text;
        } catch (const std::exception&) {
            std::cout << "Please enter a price such as 24.99.\n";
        }
    }
}

// Ask a yes/no question. Only y or Y counts as yes.
bool confirm(const std::string& question) {
    Value answer = askText(question + " (y/n): ", true);
    return *answer == "y" || *answer == "Y";
}

// Print rows as an aligned table, sizing each column to its widest value
void printTable(const std::vector<std::string>& headers, const std::vector<Row>& rows) {
    if (rows.empty()) {
        std::cout << "No matching records.\n";
        return;
    }
    // Start each width at the header length, then widen for longer data
    std::vector<size_t> width;
    for (const std::string& header : headers) {
        width.push_back(header.size());
    }
    for (const Row& row : rows) {
        for (size_t col = 0; col < row.size(); ++col) {
            width[col] = std::max(width[col], row[col].value_or("").size());
        }
    }
    std::cout << '\n';
    for (size_t col = 0; col < headers.size(); ++col) {
        std::cout << std::left << std::setw(static_cast<int>(width[col]) + 2) << headers[col];
    }
    std::cout << '\n';
    for (const Row& row : rows) {
        for (size_t col = 0; col < row.size(); ++col) {
            std::cout << std::left << std::setw(static_cast<int>(width[col]) + 2)
                      << row[col].value_or("-");
        }
        std::cout << '\n';
    }
}

// ---------- Primary functions for main ----------

static void displayMenu() {
    std::cout << "\nUp and Down Golf Menu:\n"
    << "1. Add to database\n"
    << "2. Update database\n"
    << "3. Delete from database\n"
    << "4. Perform transaction\n"
    << "5. Generate report\n"
    << "6. Quit (Exit program)\n";
}

// ---------- 1. Add options ----------

// TODO: Add functions for adding products and fittings
static void addBrand(Database& db) {
    // Name is required; phone and email may be left blank (stored as NULL)
    Value name = askText("Brand name: ", true);
    Value phone = askText("Phone (optional): ", false);
    Value email = askText("Email (optional): ", false);
    db.execute("INSERT INTO BRAND (NAME, PHONE, EMAIL) VALUES (?, ?, ?)", {name, phone, email});
    std::cout << "Brand added with ID " << db.lastInsertId() << ".\n";
}

static void addCustomer(Database& db) {
    Value name = askText("Customer name: ", true);
    Value phone;
    Value email;
    // The table requires a phone number or an email address, so ask until we have one
    do {
        phone = askText("Phone (optional if you give an email): ", false);
        email = askText("Email (optional if you give a phone): ", false);
        if (!phone && !email) {
            std::cout << "A customer needs a phone number or an email address.\n";
        }
    } while (!phone && !email);
    db.execute("INSERT INTO CUSTOMER (NAME, PHONE, EMAIL) VALUES (?, ?, ?)", {name, phone, email});
    std::cout << "Customer added with ID " << db.lastInsertId() << ".\n";
}

// Add Option for the menu
static void addOption(Database& db) {
    std::cout << "\nAdd to which table?\n"
              << "1. Brand\n"
              << "2. Customer\n"
              << "3. Back\n";
    int choice = askInt("Choice: ");
    switch (choice) {
        case 1: addBrand(db); break;
        case 2: addCustomer(db); break;
        case 3: break;
        default: std::cout << "Please make a valid choice (1-3).\n";
    }
}

// ---------- 2. Update Options ----------

static void updateProductPrice(Database& db) {
    int id = askInt("Product ID: ");
    std::string price = askPrice("New price: ");
    // execute returns how many rows changed, so 0 means no product had that ID
    int changed = db.execute("UPDATE PRODUCT SET PRICE = ? WHERE PRODUCT_ID = ?",
                             {price, std::to_string(id)});
    std::cout << (changed > 0 ? "Price updated.\n" : "No product has that ID.\n");
}

static void updatePartQuantity(Database& db) {
    int id = askInt("Part ID: ");
    int quantity = askCount("New quantity: ");
    int changed = db.execute("UPDATE PART SET QUANTITY = ? WHERE PART_ID = ?",
                             {std::to_string(quantity), std::to_string(id)});
    std::cout << (changed > 0 ? "Quantity updated.\n" : "No part has that ID.\n");
}

// Update option for the menu
static void updateOption(Database& db) {
    std::cout << "\nUpdate which table?\n1. Product (price)\n2. Part (quantity)\n3. Back\n";
    int choice = askInt("Choice: ");
    switch (choice) {
        case 1: updateProductPrice(db); break;
        case 2: updatePartQuantity(db); break;
        case 3: break;
        default: std::cout << "Please make a valid choice (1-3).\n";
    }
}

// ---------- 3. Delete Options ----------
// TODO: Add options for deleting several other things from the DB like products
static void deleteBrand(Database& db) {
    int id = askInt("Brand ID to delete: ");
    if (!confirm("Delete brand " + std::to_string(id) + "?")) {
        std::cout << "Cancelled.\n";
        return;
    }
    try {
        int changed = db.execute("DELETE FROM BRAND WHERE BRAND_ID = ?", {std::to_string(id)});
        std::cout << (changed > 0 ? "Brand deleted.\n" : "No brand has that ID.\n");
    } catch (const std::exception&) {
        // Foreign keys are on, so a brand that still has products cannot be deleted
        throw std::runtime_error("That brand still has products. Nothing was deleted.");
    }
}

// Delete option for the menu
static void deleteOption(Database& db) {
    std::cout << "\nDelete from which table?\n1. Brand\n2. Back\n";
    int choice = askInt("Choice: ");
    switch (choice) {
        case 1: deleteBrand(db); break;
        case 2: break;
        default: std::cout << "Please make a valid choice (1-2).\n";
    }
}

// ---------- 4. Transaction Options ----------

// TODO: Change this option to a menu option and create separate repairOption,
// saleOption, and fittingOption
static void transactionOption(Database& db) {
    // Collect all input first, so the transaction is never open while the user types
    int productId = askInt("Product ID being sold: ");
    Value customerId = askOptionalInt("Customer ID (leave blank for a walk-in): ");
    Value payment = askText("Payment method (Cash, Credit Card, Debit Card): ", true);

    db.begin();
    try {
        // Step 1: look up the price, which becomes the sale total
        std::vector<Row> found = db.query("SELECT PRICE FROM PRODUCT WHERE PRODUCT_ID = ?",
                                          {std::to_string(productId)});
        if (found.empty()) {
            throw std::runtime_error("No product has that ID.");
        }
        std::string price = *found[0][0];

        // Step 2: create the sale record
        db.execute("INSERT INTO SALE (TOTAL, DATE_TIME, PAYMENT_METHOD, CUSTOMER_ID) "
                   "VALUES (?, datetime('now', 'localtime'), ?, ?)",
                   {price, payment, customerId});
        std::string saleId = std::to_string(db.lastInsertId());

        // Step 3: link the product to the sale
        db.execute("INSERT INTO SALE_PRODUCT (SALE_ID, PRODUCT_ID) VALUES (?, ?)",
                   {saleId, std::to_string(productId)});

        // Step 4: remove one from stock. The table refuses to go below 0,
        // so selling an out-of-stock product fails here and undoes steps 2 and 3.
        db.execute("UPDATE PRODUCT SET QUANTITY_IN_STOCK = QUANTITY_IN_STOCK - 1 "
                   "WHERE PRODUCT_ID = ?",
                   {std::to_string(productId)});

        // Everything worked, so save all of it at once
        db.commit();
        std::cout << "Sale " << saleId << " recorded. Total: $" << price << '\n';
    } catch (const std::exception& e) {
        // Something failed, so undo every change made since begin()
        try {
            db.rollback();
        } catch (const std::exception&) {
            // SQLite may already have undone it; nothing more to do
        }
        std::cout << "Sale cancelled; nothing was saved. Reason: " << e.what() << '\n';
    }
}

// ---------- 5. Reports ----------
static void salesReport(Database& db) {
    // LEFT JOIN keeps walk-in sales, which have no customer
    std::vector<Row> rows = db.query(
        "SELECT SALE.SALE_ID, SALE.DATE_TIME, COALESCE(CUSTOMER.NAME, 'Walk-in'), "
        "       PRODUCT.NAME, PRODUCT.PRICE "
        "FROM SALE "
        "JOIN SALE_PRODUCT ON SALE.SALE_ID = SALE_PRODUCT.SALE_ID "
        "JOIN PRODUCT ON SALE_PRODUCT.PRODUCT_ID = PRODUCT.PRODUCT_ID "
        "LEFT JOIN CUSTOMER ON SALE.CUSTOMER_ID = CUSTOMER.CUSTOMER_ID "
        "ORDER BY SALE.SALE_ID");
    printTable({"Sale", "Date", "Customer", "Product", "Price"}, rows);
}

static void productsByBrandReport(Database& db) {
    std::vector<Row> rows = db.query(
        "SELECT PRODUCT.PRODUCT_ID, PRODUCT.NAME, BRAND.NAME, PRODUCT.PRICE, "
        "       PRODUCT.QUANTITY_IN_STOCK "
        "FROM PRODUCT "
        "JOIN BRAND ON PRODUCT.BRAND_ID = BRAND.BRAND_ID "
        "ORDER BY BRAND.NAME, PRODUCT.NAME");
    printTable({"ID", "Product", "Brand", "Price", "In stock"}, rows);
}

// Report option for the menu
static void reportOption(Database& db) {
    std::cout << "\nWhich report?\n"
              << "1. Sales (sale, customer, product)\n"
              << "2. Products by brand\n3. Back\n";
    int choice = askInt("Choice: ");
    switch (choice) {
        case 1: salesReport(db); break;
        case 2: productsByBrandReport(db); break;
        case 3: break;
        default: std::cout << "Please make a valid choice (1-3).\n";
    }
}

int main() {
    try {
        // Open the database and begin the interactive loop
        Database db(GOLF_DB_PATH);  // full path to golf.db, set in CMakeLists.txt
        bool running = true;
        while (running) {
            displayMenu();
            int choice = askInt("Choice: ");
            try {
                switch (choice) {
                    case 1: addOption(db); break;
                    case 2: updateOption(db); break;
                    case 3: deleteOption(db); break;
                    case 4: transactionOption(db); break;
                    case 5: reportOption(db); break;
                    case 6: running = false; break;
                    default: std::cout << "Please make a valid choice (1-6).\n";
                }
            }
            // Failed option displays error message and returns to menu
            catch (const std::exception& e) {
                std::cout << "That didn't work: " << e.what() << '\n';
            }
        }
    }
    // Throw an error and exit if anything breaks
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }
}