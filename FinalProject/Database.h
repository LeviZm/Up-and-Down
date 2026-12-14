/* Program name: Database.h
 * Author: Levi Melangton
 * Date last updated: 12/12/2026
 * Purpose: Declare the Database class, which manages one SQLite connection
 */

#ifndef DATABASE_H
#define DATABASE_H

#include <optional>
#include <string>
#include <vector>
#include <sqlite3.h>

// A value going into or coming out of the database. std::nullopt means SQL NULL.
using Value = std::optional<std::string>;
using Row = std::vector<Value>;
 
// Owns one SQLite connection. Every function throws std::runtime_error on failure.
class Database {
public:
    explicit Database(const std::string& path);  // file must already exist
    ~Database();

    Database(const Database&) = delete;
    Database& operator=(const Database&) = delete;

    // SELECT: returns every matching row. params fill the ? marks in order.
    std::vector<Row> query(const std::string& sql, const std::vector<Value>& params = {});

    // INSERT, UPDATE, DELETE: returns the number of rows changed.
    int execute(const std::string& sql, const std::vector<Value>& params = {});

    // The ID SQLite gave the most recent insert on this connection.
    long long lastInsertId() const;

    // Group several changes so they all succeed or all fail.
    void begin();
    void commit();
    void rollback();

private:
    sqlite3* db = nullptr;
};

#endif