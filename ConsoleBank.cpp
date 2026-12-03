#include <iostream>
#include <optional>
#include "BankAccount.h"

static int getNumberInput() {
    int number = 0;

    while (!std::cin >> number) {
        std::cout << "Please enter a number\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "\n";
    }

    return number;
}

int main()
{
    std::cout << "=====================\n     Bank Account    \n=====================\n";

    std::string ownerName;
    double amount;
    int chosenOption  = 0;

    std::cout << "Enter a name to create an account:\n";
    std::cin >> ownerName;
    std::cout << "\n";

    BankAccount account(ownerName);

    std::cout << "Account created\n\n";
    

    while (chosenOption != 5)
    {
        std::cout << "=====================\n     Bank Account    \n=====================\n";

        std::cout << "1. Check Balance\n"
            << "2. Deposit money\n"
            << "3. Withdraw money\n"
            << "4. Account information\n"
            << "5. Exit\n\n";

        std::cout << "Choose an option:\n";
        chosenOption = getNumberInput();
        std::cout << "\n";

        switch (chosenOption) {
            case 1:
                std::cout << "Current balance: " << account.getBalance() << "\n\n";
                break;
            case 2:
                std::cout << "Enter an amount: ";
                amount = getNumberInput();
                account.deposit(amount);
                break;
            case 3:
                std::cout << "Enter an amount: ";
                amount = getNumberInput();
                account.withdraw(amount);
                break;
            case 4:
                account.displayInfo();
                break;
            case 5:
                return 0;
            default:
                std::cout << "Please enter a valid number\n\n";
        }
    }
    return 0;
}