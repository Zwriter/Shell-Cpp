#include <iostream>
#include <string>
#include <format>

std::string input;

int main() {
  // Flush after every std::cout / std:cerr
  std::cout << std::unitbuf;
  std::cerr << std::unitbuf;

  //Start of program
  std::cout << "$ ";

  std::cin >> input;

  if(!input.empty()){
    std::cout << input << ": command not found";
  }

}
