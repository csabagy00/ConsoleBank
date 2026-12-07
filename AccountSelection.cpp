#include "AccountSelection.h"
#include "Utilities.h"

BankAccount AccountSelection::selectAccount(AccountSerializer& serializer) {
    int accountId = 0;
    std::cout << "=====================\n     Bank Account    \n=====================\n";
    std::vector<BankAccount> accounts = getBankAccounts(serializer);
    std::cout << "0. Create new account\n\n";
    std::cout << "Choose an account:\n";

    for (size_t i = 0; i < accounts.size(); i++)
        std::cout << i + 1 << ". " << accounts[i].getOwnerName() << "\n";

    accountId = Utilities::getNumberInput();

    return getSelectedAccount(accountId, accounts);
}

std::vector<BankAccount> AccountSelection::getBankAccounts(AccountSerializer serializer) {
    std::vector<AccountInfo> infos = serializer.loadAccount();

    std::vector<BankAccount> accounts;

    if (infos.empty())
    {
        accounts.push_back(createAccount());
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

BankAccount AccountSelection::getSelectedAccount(int& accountId, std::vector<BankAccount>& accounts) {
    if (accountId == 0)
        return createAccount();

    return accounts.at(accountId - 1);
}

BankAccount AccountSelection::createAccount() {
    std::string ownerName;
    std::cout << "Enter a name to create an account:\n";
    std::cin >> ownerName;
    std::cout << "\n";

    std::cout << "Account created\n\n";

    return BankAccount(ownerName);
}