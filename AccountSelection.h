#pragma once
#include <iostream>
#include "BankAccount.h"
#include "AccountSerializer.h"

static class AccountSelection
{
private:
	static BankAccount getSelectedAccount(int& accountId, std::vector<BankAccount>& accounts);
	static std::vector<BankAccount> getBankAccounts(AccountSerializer serializer);
	static BankAccount createAccount();
public:
	static BankAccount selectAccount(AccountSerializer& serializer);
};

