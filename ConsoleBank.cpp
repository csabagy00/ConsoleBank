#include <iostream>
#include <optional>
#include "BankAccount.h"
#include "AccountInfo.h"
#include "AccountSerializer.h"
#include <algorithm>
#include <fstream>

static int getNumberInput() {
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

std::vector<Transaction> filterTransactions(std::vector<Transaction>& all, TransactionType transactionType) {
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

bool CheckIfAnyTransaction(std::vector<Transaction> transactions) {
    if (transactions.empty()) {
        std::cout << "There are no transactions\n\n";
        return false;
    }

    return true;
}

void transactionsMenu(BankAccount& account) {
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
        transOption = getNumberInput();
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

static std::vector<BankAccount> getBankAccount(AccountSerializer serializer) {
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

    std::vector<BankAccount> accounts = getBankAccount(serializer);

    std::cout << "Choose an account:\n";

    for (size_t i = 0; i < accounts.size(); i++)
        std::cout << i + 1 << ". " << accounts[i].getOwnerName() << "\n";

    accountIndex = getNumberInput();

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
        chosenOption = getNumberInput();
        std::cout << "\n";
        ;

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
                transactionsMenu(account);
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