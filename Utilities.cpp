#include "Utilities.h"
#include <iostream>

int Utilities::getNumberInput() {
    int number = 0;

    std::cin >> number;

    while (!std::cin >> number) {
        std::cout << "Please enter a number\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "\n";
    }

    return number;
}
