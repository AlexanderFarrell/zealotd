#pragma once
#include <functional>
#include <unordered_map>
#include <string>
#include <vector>

typedef std::vector<std::string> command_args;

extern const std::unordered_map<std::string, std::function<void(command_args&)>> commands;