#include <iostream>
#include <fstream>
#include "BankAccount.h"
#include "AccountInfo.h"
#include "AccountSerializer.h"
#include "Utilities.h"
#include "TransactionMenu.h"

static std::vector<BankAccount> getBankAccounts(AccountSerializer serializer) {
    std::vector<AccountInfo> infos = serializer.loadAccount();

    std::vector<BankAccount> accounts;

    if (infos.empty())
    {
        std::string ownerName;
        std::cout << "Enter a name to create an account:\n";
        std::cin >> ownerName;
        std::cout << "\n";

        std::cout << "Account created\n\n";

        accounts.push_back(BankAccount(ownerName));

        return accounts;
    }

    std::cout << "Account loaded\n\n";

    for (AccountInfo& info : infos) {
        BankAccount account = BankAccount(info.name, info.balance);
        account.setTransactions(info.transactions);

        accounts.push_back(account);
    }

    return accounts;
}

int main()
{
    std::cout << "=====================\n     Bank Account    \n=====================\n";

    AccountSerializer serializer;

    double amount;
    int chosenOption  = 0;
    int accountIndex = 0;

    std::vector<BankAccount> accounts = getBankAccounts(serializer);

    std::cout << "Choose an account:\n";

    for (size_t i = 0; i < accounts.size(); i++)
        std::cout << i + 1 << ". " << accounts[i].getOwnerName() << "\n";

    accountIndex = Utilities::getNumberInput();

    BankAccount account = accounts[accountIndex - 1];

    while (chosenOption != 6)
    {
        std::cout << "=====================\n     Bank Account    \n=====================\n";

        std::cout << "1. Check Balance\n"
            << "2. Deposit money\n"
            << "3. Withdraw money\n"
            << "4. Transactions\n"
            << "5. Account information\n"
            << "6. Exit\n\n";

        std::cout << "Choose an option:\n";
        chosenOption = Utilities::getNumberInput();
        std::cout << "\n";
        ;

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
                return 0;
            default:
                std::cout << "Please enter a valid number\n\n";
        }
    }
    return 0;
}