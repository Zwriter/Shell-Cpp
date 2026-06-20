#include "builtins.h"
#include "path_utils.h"
#include <iostream>
#include <filesystem>
#include <cstdlib>

void run_echo(std::vector<std::string> args){
    for(std::string arg : args){
        std::cout << arg << ' ';
    }
    std::cout << std::endl;
}
//Doen't clear the window use ithe method 
void run_clear(std::vector<std::string> args){
    std::cout << "\033[2J\033[H";
}

void run_type(std::vector<std::string> args){
    if(args.empty()) return;
    auto command = args[0];

    if (command == "exit" || builtins.find(command) != builtins.end()) {
        std::cout << command << " is a shell builtin" << std::endl;
        return;
    }

    const char* path_env = std::getenv("PATH");
    if (path_env != nullptr) {
        auto dirs = split_path(path_env);
        auto found = find_executable_path(command, dirs);
        if (found) {
            std::cout << command << " is " << found->string() << std::endl;
            return;
        }
    }

    std::cout << command << ": not found" << std::endl;
}

void run_pwd(std::vector<std::string> args){
    std::cout << std::filesystem::current_path().string() << std::endl;
}

void run_cd(std::vector<std::string> args){
    if (args.empty()) return;

    std::string path;
    if (args[0] == "~") {
        const char* home = std::getenv("HOME");
        if (home == nullptr) {
            std::cout << "cd: HOME not set" << std::endl;
            return;
        }
        path = home;
    } else {
        path = args[0];
    }

    std::error_code ec;
    if (!std::filesystem::is_directory(path, ec) || ec) {
        std::cout << "cd: " << path << ": No such file or directory" << std::endl;
        return;
    }

    std::filesystem::current_path(path, ec);
    if (ec) {
        std::cout << "cd: " << path << ": " << ec.message() << std::endl;
    }
}

//Refactor to use the args not the tokens
void run_external_command(std::vector<std::string> args){
    if(args.empty()) return;
    auto command = args[0];

    const char* path_env = std::getenv("PATH");
    if (path_env != nullptr) {
        auto dirs = split_path(path_env);
        auto found = find_executable_path(command, dirs);
        if (found) {
            std::string command_line = command;
            for (size_t i = 1; i < args.size(); ++i) {
                command_line += " " + args[i];
            }
            std::system(command_line.c_str());
            return;
        }
    }

    std::cout << command << ": not found" << std::endl;
}

std::unordered_map<std::string, BuiltinFn> builtins = {
    {"echo", run_echo},
    {"clear", run_clear},
    {"type", run_type},
    {"pwd", run_pwd},
    {"cd", run_cd},
};