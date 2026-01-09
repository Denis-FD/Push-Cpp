#include "push_storage.h"

#include <chrono>
#include <format>
#include <sqlite3.h>
#include <sstream>
#include <string_view>
#include <unordered_map>

namespace push_storage {
namespace {
using namespace std::literals;

// Таблицы
constexpr std::string_view kPushEventsTableKey = "PushEvents";
constexpr std::string_view kTypeIdTableKey = "TypeId";
constexpr std::string_view kPriorityIdTableKey = "PriorityId";
constexpr std::string_view kSenderIdTableKey = "SenderId";

// PushEvents tab column names
const std::string TYPE_ID = "type_id";
const std::string PRIORITY_ID = "priority_id";
const std::string SENDER_ID = "sender_id";
const std::string PAYLOAD = "payload";
const std::string TIMESTAMP = "timestamp";

// TypeId tab column names
const std::string TYPE_DESCRIPTION = "type_description";
// PriorityId tab column names
const std::string PRIORITY_DESCRIPTION = "priority_description";
// Sender tab column names
const std::string SENDER_DESCRIPTION = "sender_description";

// Certain descriptions
const std::string TYPE1_DESCRIPTION = "Push type 1";
const std::string TYPE2_DESCRIPTION = "Push type 2";
const std::string NOTIFICATION_DESCRIPTION = "Push that notificate";
const std::string WARNING_DESCRIPTION = "Push that warning";
const std::string ALERT_DESCRIPTION = "Push that alert";
const std::string SENDER0 = "Test";
const std::string SENDER1 = "Admin";

// Sender IDs
const int TEST_SENDER_ID = 0;
const int ADMIN_SENDER_ID = 1;

// Возвращает мапу с SQL-запросами на создание таблиц
std::unordered_map<std::string_view, std::string> GetSqlCreateTabQueries() {
    std::unordered_map<std::string_view, std::string> sql_strings;

    sql_strings[kPushEventsTableKey] = std::format(
        "CREATE TABLE {} ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT NOT NULL, "
        "{} TINYINT NOT NULL, "
        "{} TINYINT NOT NULL, "
        "{} TEXT NOT NULL, "
        "{} INTEGER NOT NULL, "
        "{} TEXT NOT NULL);",
        kPushEventsTableKey,
        TYPE_ID,
        PRIORITY_ID,
        PAYLOAD,
        SENDER_ID,
        TIMESTAMP);

    sql_strings[kTypeIdTableKey] = std::format("CREATE TABLE {} ({} TINYINT PRIMARY KEY NOT NULL, {} TEXT NOT NULL);",
                                               kTypeIdTableKey,
                                               TYPE_ID,
                                               TYPE_DESCRIPTION);

    sql_strings[kPriorityIdTableKey] =
        std::format("CREATE TABLE {} ({} TINYINT PRIMARY KEY NOT NULL, {} TEXT NOT NULL);",
                    kPriorityIdTableKey,
                    PRIORITY_ID,
                    PRIORITY_DESCRIPTION);

    sql_strings[kSenderIdTableKey] = std::format("CREATE TABLE {} ({} INTEGER PRIMARY KEY NOT NULL, {} TEXT NOT NULL);",
                                                 kSenderIdTableKey,
                                                 SENDER_ID,
                                                 SENDER_DESCRIPTION);

    return sql_strings;
}

// Возвращает мапу с SQL-запросами на заполнение таблиц начальными данными
std::unordered_map<std::string_view, std::string> GetSqlFillTabQueries() {
    std::unordered_map<std::string_view, std::string> sql_strings;

    sql_strings[kTypeIdTableKey] = std::format("INSERT INTO {} ({}, {}) VALUES ({}, '{}'), ({}, '{}');",
                                               kTypeIdTableKey,
                                               TYPE_ID,
                                               TYPE_DESCRIPTION,
                                               static_cast<int>(PushType::Type1),
                                               TYPE1_DESCRIPTION,
                                               static_cast<int>(PushType::Type2),
                                               TYPE2_DESCRIPTION);

    sql_strings[kPriorityIdTableKey] = std::format("INSERT INTO {} ({}, {}) VALUES ({}, '{}'), ({}, '{}'), ({}, '{}');",
                                                   kPriorityIdTableKey,
                                                   PRIORITY_ID,
                                                   PRIORITY_DESCRIPTION,
                                                   static_cast<int>(PushPriority::Notification),
                                                   NOTIFICATION_DESCRIPTION,
                                                   static_cast<int>(PushPriority::Warning),
                                                   WARNING_DESCRIPTION,
                                                   static_cast<int>(PushPriority::Alert),
                                                   ALERT_DESCRIPTION);

    sql_strings[kSenderIdTableKey] = std::format("INSERT INTO {} ({}, {}) VALUES({}, '{}'), ({}, '{}');",
                                                 kSenderIdTableKey,
                                                 SENDER_ID,
                                                 SENDER_DESCRIPTION,
                                                 TEST_SENDER_ID,
                                                 SENDER0,
                                                 ADMIN_SENDER_ID,
                                                 SENDER1);

    return sql_strings;
}

// Экранирование одинарных кавычек
std::string ScreenQuote(const std::string& str) {
    std::string res;
    for (char c : str) {
        res += c;
        if (c == '\'')
            res += '\'';  // удвоить одинарную кавычку
    }
    return res;
}

// Текущее время
std::string GetCurrentTime() {
    auto now = std::chrono::system_clock::now();
    auto time_t_now = std::chrono::system_clock::to_time_t(now);
    std::stringstream ss;
    ss << std::put_time(std::localtime(&time_t_now), "%Y-%m-%d %H:%M:%S");
    return ss.str();
}

}  // namespace

// Класс PushStorage
class PushStorage : public IPushStorage {
public:
    explicit PushStorage(const std::string& db_name) : db_name_{db_name}, db_(nullptr) {}

    bool OpenDatabase() override;
    bool InsertPush(int sender_id, const IPush& push) override;
    std::optional<std::string> GetLastError() const override;
    ~PushStorage();

private:
    bool ExecSqlQuery(const std::string& sql_query);
    bool InitTabs();
    bool CreateTabs();
    bool FillTabs();
    bool IsTableExists(const std::string& tab_name);

    std::optional<std::string> last_error_{};
    sqlite3* db_;
    std::string db_name_;
};

bool PushStorage::OpenDatabase() {
    if (sqlite3_open(db_name_.c_str(), &db_)) {
        last_error_ = sqlite3_errmsg(db_);
        return false;
    }
    if (!IsTableExists(std::string(kPushEventsTableKey))) {
        return InitTabs();
    }
    return true;
}

bool PushStorage::InsertPush(int sender_id, const IPush& push) {
    const std::string sql_insert = std::format("INSERT INTO {} ({}, {}, {}, {}, {}) VALUES({}, {}, '{}', '{}', '{}');",
                                               kPushEventsTableKey,
                                               TYPE_ID,
                                               PRIORITY_ID,
                                               PAYLOAD,
                                               SENDER_ID,
                                               TIMESTAMP,
                                               static_cast<int>(push.type),
                                               static_cast<int>(push.priority),
                                               ScreenQuote(push.payload),
                                               sender_id,
                                               GetCurrentTime());
    return ExecSqlQuery(sql_insert);
}

std::optional<std::string> PushStorage::GetLastError() const {
    return last_error_;
}

PushStorage::~PushStorage() {
    if (db_)
        sqlite3_close(db_);
}

bool PushStorage::ExecSqlQuery(const std::string& sql_query) {
    char* error_msg = nullptr;
    if (sqlite3_exec(db_, sql_query.c_str(), nullptr, nullptr, &error_msg) != SQLITE_OK) {
        last_error_ = std::move(error_msg);
        return false;
    }
    return true;
}

bool PushStorage::InitTabs() {
    return CreateTabs() && FillTabs();
}

bool PushStorage::CreateTabs() {
    for (const auto& [tab_name, create_query] : GetSqlCreateTabQueries()) {
        if (!ExecSqlQuery(create_query))
            return false;
    }
    return true;
}

bool PushStorage::FillTabs() {
    for (const auto& [tab_name, insert_query] : GetSqlFillTabQueries()) {
        if (!ExecSqlQuery(insert_query))
            return false;
    }
    return true;
}

bool PushStorage::IsTableExists(const std::string& tab_name) {
    sqlite3_stmt* stmt = nullptr;
    const std::string sql =
        std::format("SELECT COUNT(*) FROM sqlite_master WHERE type='table' AND name='{}'", tab_name);

    if (sqlite3_prepare_v2(db_, sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
        last_error_ = sqlite3_errmsg(db_);
        return false;
    }

    bool exists = false;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        exists = sqlite3_column_int(stmt, 0) > 0;
    } else {
        last_error_ = sqlite3_errmsg(db_);
    }

    sqlite3_finalize(stmt);
    return exists;
}

// Factory
std::unique_ptr<IPushStorage> makeStorage(const std::string& db_name) {
    return std::make_unique<PushStorage>(db_name);
}

}  // namespace push_storage
