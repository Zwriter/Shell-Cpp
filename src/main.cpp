#include <iostream>
#include <string>

std::string read_command(){
  std::string console_input;

  std::cout << "$ ";
  std::getline(std::cin, console_input);

  return console_input;
}

void execute_command(std::string input){
  std::cout << input << ": command not found" << std::endl;
}

int main() {
  // Flush after every std::cout / std:cerr
  std::cout << std::unitbuf;
  std::cerr << std::unitbuf;

  //Start of program

  while(true){
    std::string input = read_command();
    if(input == "exit") break;
    execute_command(input);
  }
}
