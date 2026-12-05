#include "TransactionMenu.h"
#include "Utilities.h"
#include <algorithm>
#include <iostream>

std::vector<Transaction> TransactionMenu::filterTransactions(std::vector<Transaction>& all, TransactionType transactionType) {
    std::vector<Transaction> filtered;

    std::copy_if(
        all.begin(),
        all.end(),
        std::back_inserter(filtered),
        [transactionType](Transaction& transaction) {
            return transaction.getType() == transactionType;
        });

    return filtered;
}

bool TransactionMenu::CheckIfAnyTransaction(std::vector<Transaction> transactions) {
    if (transactions.empty()) {
        std::cout << "There are no transactions\n\n";
        return false;
    }

    return true;
}

void TransactionMenu::transactionsMenu(BankAccount& account) {
    int transOption = 0;
    std::vector<Transaction> transactions;
    std::vector<Transaction> deposits;
    std::vector<Transaction> withdraws;

    while (transOption != 4) {
        std::cout << "=====================\n     Bank Account    \n=====================\n";
        std::cout << "Transactions\n\n";

        std::cout << "1. All\n"
            << "2. Deposits\n"
            << "3. Withdraws\n"
            << "4. Back\n\n";

        std::cout << "Choose an option:\n";
        transOption = Utilities::getNumberInput();
        std::cout << "\n";

        transactions = account.getTransactions();

        switch (transOption) {
        case 1:
            if (!CheckIfAnyTransaction(transactions))
                break;

            for (Transaction& transaction : transactions)
                transaction.display();

            std::cout << "\n";
            break;
        case 2:
            deposits = filterTransactions(transactions, TransactionType::Deposit);

            if (!CheckIfAnyTransaction(deposits))
                break;

            for (Transaction& transaction : deposits)
                transaction.display();

            std::cout << "\n";
            break;
        case 3:
            withdraws = filterTransactions(transactions, TransactionType::Withdrawal);

            if (!CheckIfAnyTransaction(withdraws))
                break;

            for (Transaction& transaction : withdraws)
                transaction.display();

            std::cout << "\n";
            break;
        case 4:
            break;
        default:
            if (std::cin.fail())
            {
                std::cout << "Please enter a valid number!\n\n";
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
            break;
        }
    }
}