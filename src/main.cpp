#include <iostream>
#include <string>
#include <vector>
#include <sstream>

#include <functional>
#include <unordered_map>

std::vector<std::string> tokenize(const std::string& input){
  std::vector<std::string> tokens;
  std::istringstream iss(input);
  std::string token;

  while(iss >> token){
    tokens.push_back(token);
  }

  return tokens;
}

void run_echo(std::vector<std::string> args);
void run_type(std::vector<std::string> args);

std::unordered_map<std::string, std::function<void(std::vector<std::string>)>> builtins = {
  {"echo", run_echo},
  {"type", run_type},
};

void run_echo(std::vector<std::string> args){
  if(args.empty()) return;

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
  } else {
    std::cout << command << ": not found" << std::endl;
  }
}

int main() {
  std::cout << std::unitbuf;
  std::cerr << std::unitbuf;

  while(true){
    std::string input;
    std::cout << "$ ";
    std::getline(std::cin, input);

    auto tokens = tokenize(input);
    if(tokens.empty()) continue;

    const std::string& command = tokens[0];
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());

    if(command == "exit") break;

    auto it = builtins.find(command);
    if (it != builtins.end()) {
      it->second(args);
    } else {
      std::cout << command << ": command not found" << std::endl;
    }
  }
}