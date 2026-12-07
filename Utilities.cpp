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

//std::vector<BankAccount> Utilities::getBankAccounts(AccountSerializer serializer) {
//    std::vector<AccountInfo> infos = serializer.loadAccount();
//
//    std::vector<BankAccount> accounts;
//
//    if (infos.empty())
//    {
//        accounts.push_back(createAccount());
//        return accounts;
//    }
//
//    std::cout << "Account loaded\n\n";
//
//    for (AccountInfo& info : infos) {
//        BankAccount account = BankAccount(info.name, info.balance);
//        account.setTransactions(info.transactions);
//
//        accounts.push_back(account);
//    }
//
//    return accounts;
//}

//BankAccount Utilities::createAccount() {
//    std::string ownerName;
//    std::cout << "Enter a name to create an account:\n";
//    std::cin >> ownerName;
//    std::cout << "\n";
//
//    std::cout << "Account created\n\n";
//
//    return BankAccount(ownerName);
//}
