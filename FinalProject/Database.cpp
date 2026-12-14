/* Program name: Database.cpp
 * Author: Levi Melangton
 * Date last updated: 12/12/2026
 * Purpose: Implement the Database class: queries, changes and transactions
 */

#include "Database.h"

#include <memory>
#include <stdexcept>

namespace {

// A prepared statement that finalizes itself, even if an exception is thrown.
using Statement = std::unique_ptr<sqlite3_stmt, decltype(&sqlite3_finalize)>;

Statement prepare(sqlite3* db, const std::string& sql, const std::vector<Value>& params) {
    sqlite3_stmt* raw = nullptr;
    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &raw, nullptr) != SQLITE_OK) {
        throw std::runtime_error(sqlite3_errmsg(db));
    }
    Statement stmt(raw, &sqlite3_finalize);

    // Without this check, a forgotten parameter would silently become NULL.
    if (sqlite3_bind_parameter_count(raw) != static_cast<int>(params.size())) {
        throw std::runtime_error("Wrong number of parameters for: " + sql);
    }

    for (int i = 0; i < static_cast<int>(params.size()); ++i) {
        const Value& value = params[i];
        int result = value
            ? sqlite3_bind_text(raw, i + 1, value->c_str(), -1, SQLITE_TRANSIENT)
            : sqlite3_bind_null(raw, i + 1);
        if (result != SQLITE_OK) {
            throw std::runtime_error(sqlite3_errmsg(db));
        }
    }
    return stmt;
}

}  // namespace

Database::Database(const std::string& path) {
    if (sqlite3_open_v2(path.c_str(), &db, SQLITE_OPEN_READWRITE, nullptr) != SQLITE_OK) {
        std::string message = sqlite3_errmsg(db);
        sqlite3_close(db);  // the destructor won't run if the constructor throws
        throw std::runtime_error(message);
    }
    // SQLite ignores foreign keys unless each connection turns them on.
    if (sqlite3_exec(db, "PRAGMA foreign_keys = ON", nullptr, nullptr, nullptr) != SQLITE_OK) {
        std::string message = sqlite3_errmsg(db);
        sqlite3_close(db);
        throw std::runtime_error(message);
    }
}

Database::~Database() {
    sqlite3_close(db);  // also rolls back any unfinished transaction
}

std::vector<Row> Database::query(const std::string& sql, const std::vector<Value>& params) {
    Statement stmt = prepare(db, sql, params);
    std::vector<Row> rows;

    int result;
    while ((result = sqlite3_step(stmt.get())) == SQLITE_ROW) {
        Row row;
        for (int col = 0; col < sqlite3_column_count(stmt.get()); ++col) {
            const unsigned char* text = sqlite3_column_text(stmt.get(), col);
            if (text) {
                row.emplace_back(reinterpret_cast<const char*>(text));
            } else {
                row.emplace_back(std::nullopt);
            }
        }
        rows.push_back(row);
    }
    if (result != SQLITE_DONE) {
        throw std::runtime_error(sqlite3_errmsg(db));
    }
    return rows;
}

int Database::execute(const std::string& sql, const std::vector<Value>& params) {
    Statement stmt = prepare(db, sql, params);
    if (sqlite3_step(stmt.get()) != SQLITE_DONE) {
        throw std::runtime_error(sqlite3_errmsg(db));
    }
    return sqlite3_changes(db);
}

long long Database::lastInsertId() const {
    return sqlite3_last_insert_rowid(db);
}

void Database::begin()    { execute("BEGIN"); }
void Database::commit()   { execute("COMMIT"); }
void Database::rollback() { execute("ROLLBACK"); }
