#include <iostream>
#include <fstream>
#include "BankAccount.h"
#include "AccountSerializer.h"
#include "Utilities.h"
#include "TransactionMenu.h"
#include "AccountSelection.h"

int main()
{
    AccountSerializer serializer;

    double amount;
    int chosenOption  = 0;
    
    BankAccount account = AccountSelection::selectAccount(serializer);

    while (chosenOption != 7)
    {
        std::cout << "=====================\n     Bank Account    \n=====================\n";

        std::cout << "1. Check Balance\n"
            << "2. Deposit money\n"
            << "3. Withdraw money\n"
            << "4. Transactions\n"
            << "5. Account information\n"
            << "6. Switch account\n"
            << "7. Exit\n\n";

        std::cout << "Choose an option:\n";
        chosenOption = Utilities::getNumberInput();
        std::cout << "\n";

        switch (chosenOption) {
            case 1:
                std::cout << "Current balance: " << account.getBalance() << "\n\n";
                break;
            case 2:
                std::cout << "Enter an amount: ";
                amount = Utilities::getNumberInput();
                account.deposit(amount);
                break;
            case 3:
                std::cout << "Enter an amount: ";
                amount = Utilities::getNumberInput();
                account.withdraw(amount);
                break;
            case 4:
                TransactionMenu::transactionsMenu(account);
                break;
            case 5:
                account.displayInfo();
                break;
            case 6:
                serializer.saveAccount(account);
                account = AccountSelection::selectAccount(serializer);
                break;
            case 7:
                serializer.saveAccount(account);
                return 0;
            default:
                std::cout << "Please enter a valid number\n\n";
        }
    }
    return 0;
}