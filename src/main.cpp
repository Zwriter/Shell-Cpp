#include <iostream>
#include <string>

int main() {
  // Flush after every std::cout / std:cerr
  std::cout << std::unitbuf;
  std::cerr << std::unitbuf;

  //Start of program
  std::string input;
  bool stop = true;

  do{
    std::cout << "$ ";
    std::getline(std::cin, input);
    if(input == "exit") stop = false;
    else std::cout << input << ": command not found" << std::endl;
  }while(stop == true);

}
