#include "httplib.h"
#include <iostream>
#include <string>
#include <nlohmann/json.hpp>
#include "command.hpp"

static const std::string HOST = "127.0.0.1";
static const int PORT = 8787;

void help() {
    std::cout << "Help!\n";
}

int main(int argc, const char ** argv) {
    std::vector<std::string> args;
    for (size_t i = 1; i < argc; i++) {
        std::string arg(argv[i]);
        args.push_back(arg);
    }

    if (args.size() > 0) {
        std::string command = args[0];
        if (commands.contains(command)) {
            commands.at(command)(args);
        } else {
            std::cout << "No such command: " << command;
        }
    } else {
        help();
    }

    httplib::Client cli(HOST, PORT);

    // if (auto res = cli.Get("/item"); res && res->status == 200) {
    //     std::cout << "All items: " << res->body << "\n";
    // } else {
    //     std::cerr << "Failed to fetch items\n";
    //     return 1;
    // }

    // nlohmann::json item = {
    //     {"type", "exampleType"},
    //     {"icon", "exampleIcon"},
    //     {"title", "exampleTitle"},
    //     {"content", "exampleContent"},
    //     {"status", "exampleStatus"},
    //     {"date", "2024-06-01"},
    //     {"week", 23},
    //     {"year", 2024},
    //     {"parent_id", 0}
    // };

    // std::string body = item.dump();

    // if (auto res = cli.Post("/item", body, "application/json"); res && res->status == 201) {
    //     std::cout << "Item added: " << res->body << "\n";
    // } else {
    //     std::cerr << "Failed to add item\n" << res->body << "\n";
    //     return 1;
    // }

    return 0;
}