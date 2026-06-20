#pragma once
#include <string>
#include <vector>
#include <unordered_map>
#include <functional>

using BuiltinFn = std::function<void(std::vector<std::string>)>;

extern std::unordered_map<std::string, BuiltinFn> builtins;

void run_echo(std::vector<std::string> args);
void run_clear(std::vector<std::string> args);
void run_type(std::vector<std::string> args);
void run_pwd(std::vector<std::string> args);
void run_cd(std::vector<std::string> args);
void run_external_command(std::vector<std::string> args);