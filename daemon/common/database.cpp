#include "database.hpp"
#include <filesystem>

sqlite3* Database::db = nullptr;
const std::string sql_init_scripts = R"(
PRAGMA foreign_keys = ON;

-- 

create table if not exists item (
    item_id integer primary key,
    type text not null,
    icon text not null,
    title text not null,
    content text default '' not null,
    status text,
    date int,
    created_on int not null default (strftime('%s', 'now')),
    updated_at int not null default (strftime('%s', 'now')),
    week int,
    year int,
    parent_id int references item(item_id)
);

create table if not exists metadata (
    meta_id integer primary key,
    key text not null,
    value text default '' not null,
    item_id integer references item(item_id) not null
);
)";

static std::filesystem::path get_home_directory();

void Database::start() {
    std::filesystem::create_directories(get_home_directory() / ".zealot");
    auto path = get_home_directory() / ".zealot" / "zealot.db";
    sqlite3_open(path.c_str(), &Database::db);
    char * err_message = nullptr;
    if (sqlite3_exec(db, sql_init_scripts.c_str(), nullptr, nullptr, &err_message) != SQLITE_OK) {
        std::string err;
        if (err_message == nullptr) {
            err = sqlite3_errmsg(Database::db);
        } else {
            err = err_message;
        }
        sqlite3_free(err_message);
        throw std::runtime_error("SQL error: " + err);
    }
}

void Database::end() {
    sqlite3_close(Database::db);
}

static std::filesystem::path get_home_directory() {
    const char * home = std::getenv("HOME");
    if (home) {
        return std::filesystem::path(home);
    } 
    throw std::runtime_error("Failed to get HOME directory");
}
