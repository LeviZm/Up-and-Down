/* Program name: main.cpp
 * Author: Levi Melangton
 * Date last updated: 12/15/2026
 * Purpose: Demonstrate the usage of a database with a menu based program based on
 * my chosen business: A golf retail store named "Up and Down Golf"
 */

#include <iostream>
#include <stdexcept>
#include <string>

#include "Database.h"

void displayMenu() {
    std::cout << "\nUp and Down Golf Menu:\n"
    << "1. Add to database\n"
    << "2. Update database\n"
    << "3. Delete from database\n"
    << "4. Perform transaction\n"
    << "5. Generate report\n"
    << "6. Quit (Exit program)\n";
}

// Ask until the user types a whole number, then return it
// Throws std::runtime_error only if input ends (Ctrl+D / Ctrl+Z).
int askInt(const std::string& prompt) {
    while (true) {
        // Get user input and end if input ends
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) {
            throw std::runtime_error("Input ended.");
        }

        // Trim spaces and tabs from both ends of input
        const std::string blanks = " \t";
        size_t first = line.find_first_not_of(blanks);
        size_t last = line.find_last_not_of(blanks);
        line = (first == std::string::npos) ? "" : line.substr(first, last - first + 1);

        try { // Convert the string to int
            size_t used = 0;
            int value = std::stoi(line, &used);
            // Strictly accept int values
            if (used != line.size()) {
                throw std::invalid_argument("extra characters");
            }
            return value;
        } catch (const std::exception&) {
            std::cout << "Please enter a whole number.\n";
        }
    }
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