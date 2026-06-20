#include "builtins.h"
#include "path_utils.h"
#include <iostream>
#include <filesystem>

void run_echo(std::vector<std::string> args){
  for(std::string arg : args){
    std::cout << arg << ' ';
  }
  std::cout << std::endl;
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

std::unordered_map<std::string, BuiltinFn> builtins = {
  {"echo", run_echo},
  {"type", run_type},
};