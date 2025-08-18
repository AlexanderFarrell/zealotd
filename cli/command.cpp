#include "command.hpp"
#include "api/add.hpp"
#include "api/get.hpp"

const std::unordered_map<std::string, std::function<void(command_args&)>> commands = {
    {"add", add_item},
    {"search", search},
    {"s", search},
    {"?", search},
    {"get", get},
    {"g", get},
    {"recent", recent},
    {"day", day},
    {"today", today}
};