#include <iostream>
#include "httplib.h"
#include "common/database.hpp"
#include "api/item.hpp"
#include "api/index.hpp"

int main() {
    Database::start();
    httplib::Server server;
    index_api(server);
    item_api(server);

    std::cout << "Zealot is running\n";
    server.listen("127.0.0.1", 8787);
}