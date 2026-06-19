#include <iostream>
#include <string>
#include <vector>
#include <sstream>

std::vector<std::string> tokenize(const std::string& input){
  std::vector<std::string> tokens;
  std::istringstream iss(input);
  std::string token;

  while(iss >> token){
    tokens.push_back(token);
  }

  return tokens;
}

void run_echo(std::vector<std::string> args){
  // if(args.empty()) return;

  for(std::string arg : args){
    std::cout << arg << ' ';
  }
  std::cout << std::endl;
}

int main() {
  // Flush after every std::cout / std:cerr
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
    else if(command == "echo") run_echo(args);
    else std::cout << command << ": command not found" << std::endl;
  }
}
