#pragma once
#include "sqlite3.h"

class Database {
public:
    static sqlite3* db;
    static void start();
    static void end();
};