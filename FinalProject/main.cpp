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
void displayMenu() {
    std::cout << "\nUp and Down Golf Menu:\n"
    << "1. Add to database\n"
    << "2. Update database\n"
    << "3. Delete from database\n"
    << "4. Perform transaction\n"
    << "5. Generate report\n"
    << "6. Quit (Exit program)\n";
}


void addOption(Database& db) {

}

void updateOption(Database& db) {

}

void deleteOption(Database& db) {

}

void transactionOption(Database& db) {

}

void reportOption(Database& db) {

}

int main() {
    try {
        // Open the database and begin the interactive loop
        Database db("golf.db");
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
                    default: std::cout << "Please make a valid option choice (1-6)\n";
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