#include <iostream>
#include <string>
#include <vector>

#include "tokenizer.h"
#include "builtins.h"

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