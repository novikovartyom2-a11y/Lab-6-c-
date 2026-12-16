#include <iostream>
#include <string>

#include "lab6_tasks.h"

int main() {
  std::string choice;
  while (true) {
    std::cout << "\n1. Task 1.9\n";
    std::cout << "2. Task 2.9\n";
    std::cout << "3. Task 3.9\n";
    std::cout << "4. Task 4.9\n";
    std::cout << "5. Run all\n";
    std::cout << "0. Exit\n";
    std::cout << "Choice:";

    if (!std::getline(std::cin, choice)) {
      break;
    }

    if (choice == "1") {
      Lab6Tasks::runTask1();
    } else if (choice == "2") {
      Lab6Tasks::runTask2();
    } else if (choice == "3") {
      Lab6Tasks::runTask3();
    } else if (choice == "4") {
      Lab6Tasks::runTask4();
    } else if (choice == "5") {
      Lab6Tasks::runTask1();
      Lab6Tasks::runTask2();
      Lab6Tasks::runTask3();
      Lab6Tasks::runTask4();
    } else if (choice == "0") {
      break;
    } else {
      std::cout << "Invalid input\n";
    }
  }
  return 0;
}
