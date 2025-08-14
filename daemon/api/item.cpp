#include "item.hpp"
#include <string>
#include <nlohmann/json.hpp>
#include "../common/database.hpp"

static nlohmann::json get_item_from_row(sqlite3_stmt* stmt);

void item_api(httplib::Server& server) {
    server.Get("/item", [](auto&, auto& res) {
        const std::string sql = "SELECT item_id, type, icon, title, content, status, date, created_on, updated_at, week, year, parent_id FROM item";
        sqlite3_stmt* stmt = nullptr;
        nlohmann::json items = nlohmann::json::array();

        if (sqlite3_prepare_v2(Database::db, sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK) {
            while (sqlite3_step(stmt) == SQLITE_ROW) {
                items.push_back(get_item_from_row(stmt));
            }
            sqlite3_finalize(stmt);
        }
        res.set_content(items.dump(), "application/json");
    });

    server.Post("/item", [](auto& req, auto& res) {
        try {
            nlohmann::json j = nlohmann::json::parse(req.body);

            std::string type = j.value("type", "");
            std::string icon = j.value("icon", "");
            std::string title = j.value("title", "");
            std::string content = j.value("content", "");
            std::string status = j.value("status", "");
            std::string date = j.value("date", "");
            int week = j.value("week", 0);
            int year = j.value("year", 0);
            int parent_id = j.value("parent_id", 0);

            const std::string sql = "INSERT INTO item (type, icon, title, content, status, date, week, year, parent_id)"
                " VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?);";
            sqlite3_stmt* stmt = nullptr;

            if (sqlite3_prepare_v2(Database::db, sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
                std::string err = sqlite3_errmsg(Database::db);
                res.status = 500;
                res.set_content(nlohmann::json({{"status", "error"}, {"message", err}}).dump(), "application/json");
                return;
            }

            sqlite3_bind_text(stmt, 1, type.c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_text(stmt, 2, icon.c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_text(stmt, 3, title.c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_text(stmt, 4, content.c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_text(stmt, 5, status.c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_text(stmt, 6, date.c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_int(stmt, 7, week);
            sqlite3_bind_int(stmt, 8, year);
            if (parent_id <= 0) {
                sqlite3_bind_null(stmt, 9);
            } else {
                sqlite3_bind_int(stmt, 9, parent_id);
            }

            if (sqlite3_step(stmt) != SQLITE_DONE) {
                std::string err = sqlite3_errmsg(Database::db);
                sqlite3_finalize(stmt);
                res.status = 500;
                res.set_content(nlohmann::json({{"status", "error"}, {"message", err}}).dump(), "application/json");
                return;
            }

            sqlite3_finalize(stmt);
            res.status = 201;
            res.set_content(nlohmann::json({{"status", "ok"}}).dump(), "application/json");
        } catch (const std::exception& e) {
            res.status = 500;
            res.set_content(nlohmann::json({{"status", "error"}, {"message", e.what()}}).dump(), "application/json");
        }
    });
}

static nlohmann::json get_item_from_row(sqlite3_stmt* stmt) {
    nlohmann::json item;
    item["item_id"] = sqlite3_column_type(stmt, 0) != SQLITE_NULL ?
        sqlite3_column_int(stmt, 0) : 0;
    item["type"] = sqlite3_column_type(stmt, 1) != SQLITE_NULL ?
        reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1)) : "";
    item["icon"] = sqlite3_column_type(stmt, 2) != SQLITE_NULL ?
        reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2)) : "";
    item["title"] = sqlite3_column_type(stmt, 3) != SQLITE_NULL ?
        reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3)) : "";
    item["content"] = sqlite3_column_type(stmt, 4) != SQLITE_NULL ?
        reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4)) : "";
    item["status"] = sqlite3_column_type(stmt, 5) != SQLITE_NULL ?
        reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5)) : "";
    item["date"] = sqlite3_column_type(stmt, 6) != SQLITE_NULL ?
        reinterpret_cast<const char*>(sqlite3_column_text(stmt, 6)) : "";
    item["created_on"] = sqlite3_column_type(stmt, 7) != SQLITE_NULL ?
        reinterpret_cast<const char*>(sqlite3_column_text(stmt, 7)) : "";
    item["updated_at"] = sqlite3_column_type(stmt, 8) != SQLITE_NULL ?
        reinterpret_cast<const char*>(sqlite3_column_text(stmt, 8)) : "";
    item["week"] = sqlite3_column_type(stmt, 9) != SQLITE_NULL ?
        sqlite3_column_int(stmt, 9) : 0;
    item["year"] = sqlite3_column_type(stmt, 10) != SQLITE_NULL ?
        sqlite3_column_int(stmt, 10) : 0;
    item["parent_id"] = sqlite3_column_type(stmt, 11) != SQLITE_NULL ?
        sqlite3_column_int(stmt, 11) : 0;
    return item;
}



