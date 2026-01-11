#pragma once
#include <memory>
#include <optional>
#include <sqlite3.h>
#include <string>
#include <vector>

namespace sqlite_db {
using Row = std::vector<std::string>;
using QueryResult = std::vector<Row>;

struct SqliteDeleter {
    void operator()(sqlite3* db) const noexcept {
        sqlite3_close_v2(db);
    }
};

class Database {
public:
    explicit Database(const std::string& file_path);

    std::optional<std::string> GetLastError() const;
    sqlite3_filename GetDatabasePath() const;

    sqlite3* Handle() {
        return db_.get();
    }

    // INSERT / UPDATE / DELETE
    template <typename... Params>
    bool ExecuteNonQuery(const std::string& query, Params&&... params) {
        sqlite3_stmt* stmt = nullptr;

        if (!PrepareQuery(query, stmt, params...)) {
            sqlite3_finalize(stmt);
            return false;
        }

        auto return_code = sqlite3_step(stmt);
        if (return_code != SQLITE_DONE) {
            SetLastError();
            sqlite3_finalize(stmt);

            return false;
        }

        sqlite3_finalize(stmt);

        return true;
    }

    // SELECT
    template <typename... Params>
    std::optional<QueryResult> ExecuteQuery(const std::string& query, Params&&... params) {
        sqlite3_stmt* stmt = nullptr;

        if (!PrepareQuery(query, stmt, params...)) {
            sqlite3_finalize(stmt);

            return std::nullopt;
        }

        QueryResult result;

        int return_code = SQLITE_ROW;
        while ((return_code = sqlite3_step(stmt)) == SQLITE_ROW) {
            int col_count = sqlite3_column_count(stmt);
            Row row;
            row.reserve(col_count);

            for (int i = 0; i < col_count; ++i) {
                auto text = sqlite3_column_text(stmt, i);
                row.emplace_back(text ? reinterpret_cast<const char*>(text) : "");
            }

            result.emplace_back(std::move(row));
        }

        if (return_code != SQLITE_DONE) {
            SetLastError();
            sqlite3_finalize(stmt);

            return std::nullopt;
        }

        sqlite3_finalize(stmt);

        return result;
    }

private:
    std::unique_ptr<sqlite3, SqliteDeleter> db_;
    std::string last_error_;

    void SetLastError() {
        last_error_ = sqlite3_errmsg(db_.get()) ? sqlite3_errmsg(db_.get()) : "Unknown error";
    }

    template <typename... Params>
    bool PrepareQuery(const std::string& query, sqlite3_stmt*& stmt, Params&&... params) {
        int return_code = sqlite3_prepare_v2(db_.get(), query.c_str(), -1, &stmt, nullptr);
        if (return_code != SQLITE_OK) {
            SetLastError();

            return false;
        }

        BindParams(stmt, 1, std::forward<Params>(params)...);

        return true;
    }

    template <typename... Params>
    void BindParams(sqlite3_stmt* stmt, int start_index, Params&&... params) {
        int index = start_index;
        (BindParam(stmt, index++, std::forward<Params>(params)), ...);
    }

    void BindParam(sqlite3_stmt* stmt, int index, int value) {
        sqlite3_bind_int(stmt, index, value);
    }

    void BindParam(sqlite3_stmt* stmt, int index, const std::string& value) {
        sqlite3_bind_text(stmt, index, value.c_str(), -1, SQLITE_TRANSIENT);
    }

    void BindParam(sqlite3_stmt* stmt, int index, double value) {
        sqlite3_bind_double(stmt, index, value);
    }

    void BindParam(sqlite3_stmt* stmt, int index, int64_t value) {
        sqlite3_bind_int64(stmt, index, value);
    }

    // TODO привязку остальных типов по необходимости
};

}  // namespace sqlite_db
