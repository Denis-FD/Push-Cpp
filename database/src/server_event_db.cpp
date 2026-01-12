#include "server_event_db.h"

#include <chrono>
#include <format>
#include <iomanip>
#include <sstream>

/* =========================
 * Table / column names
 * ========================= */
static constexpr const char* kTableName = "ServerEvents";

static constexpr const char* COL_ID = "id";
static constexpr const char* COL_EVENT_TYPE = "event_type";
static constexpr const char* COL_PUSH_ID = "push_id";
static constexpr const char* COL_OWNER_TYPE = "owner_type";
static constexpr const char* COL_OWNER_ID = "owner_id";
static constexpr const char* COL_DESCRIPTION = "description";
static constexpr const char* COL_TIMESTAMP = "timestamp";

/* =========================
 * Helpers
 * ========================= */
namespace {

std::string GetCurrentTime() {
    auto now = std::chrono::system_clock::now();
    auto t = std::chrono::system_clock::to_time_t(now);

    std::tm tm{};
#ifdef _WIN32
    localtime_s(&tm, &t);
#else
    localtime_r(&t, &tm);
#endif

    std::ostringstream ss;
    ss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
    return ss.str();
}

}  // namespace

/* =========================
 * ServerEventDAO
 * ========================= */
ServerEventDAO::ServerEventDAO(sqlite_db::Database& db) : db_(db) {}

/* =========================
 * Init table
 * ========================= */
bool ServerEventDAO::InitTable() {
    db_.ExecuteNonQuery("DROP TABLE IF EXISTS ServerEvents;");

    const std::string sql = std::format(
        "CREATE TABLE IF NOT EXISTS {} ("
        "{} INTEGER PRIMARY KEY AUTOINCREMENT, "
        "{} INTEGER NOT NULL, "
        "{} INTEGER, "
        "{} INTEGER NOT NULL, "
        "{} INTEGER, "
        "{} TEXT, "
        "{} TEXT NOT NULL"
        ");",
        kTableName,
        COL_ID,
        COL_EVENT_TYPE,
        COL_PUSH_ID,
        COL_OWNER_TYPE,
        COL_OWNER_ID,
        COL_DESCRIPTION,
        COL_TIMESTAMP);

    return db_.ExecuteNonQuery(sql);
}

/* =========================
 * Server event
 * ========================= */
bool ServerEventDAO::AddServerEvent(ServerEventType type, const std::string& description) {
    const std::string sql = std::format(
        "INSERT INTO {} ({}, {}, {}, {}, {}, {}) "
        "VALUES (?, NULL, ?, NULL, ?, ?);",
        kTableName,
        COL_EVENT_TYPE,
        COL_PUSH_ID,
        COL_OWNER_TYPE,
        COL_OWNER_ID,
        COL_DESCRIPTION,
        COL_TIMESTAMP);

    return db_.ExecuteNonQuery(sql,
                               static_cast<int>(type),
                               static_cast<int>(EventOwnerType::Server),
                               description,
                               GetCurrentTime());
}

/* =========================
 * User event
 * ========================= */
bool ServerEventDAO::AddUserEvent(ServerEventType type, int user_id, const std::string& description) {
    const std::string sql = std::format(
        "INSERT INTO {} ({}, {}, {}, {}, {}, {}) "
        "VALUES (?, NULL, ?, ?, ?, ?);",
        kTableName,
        COL_EVENT_TYPE,
        COL_PUSH_ID,
        COL_OWNER_TYPE,
        COL_OWNER_ID,
        COL_DESCRIPTION,
        COL_TIMESTAMP);

    return db_.ExecuteNonQuery(sql,
                               static_cast<int>(type),
                               static_cast<int>(EventOwnerType::User),
                               user_id,
                               description,
                               GetCurrentTime());
}

/* =========================
 * Push-related event
 * ========================= */
bool ServerEventDAO::AddPushEvent(ServerEventType type, int push_id, const std::string& description) {
    const std::string sql = std::format(
        "INSERT INTO {} ({}, {}, {}, {}, {}, {}) "
        "VALUES (?, ?, ?, NULL, ?, ?);",
        kTableName,
        COL_EVENT_TYPE,
        COL_PUSH_ID,
        COL_OWNER_TYPE,
        COL_OWNER_ID,
        COL_DESCRIPTION,
        COL_TIMESTAMP);

    return db_.ExecuteNonQuery(sql,
                               static_cast<int>(type),
                               push_id,
                               static_cast<int>(EventOwnerType::Server),
                               description,
                               GetCurrentTime());
}
