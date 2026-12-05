#pragma once
#include <vector>
#include "BankAccount.h"
#include "AccountSerializer.h"

static class Utilities
{
public:
	static int getNumberInput();
	static std::vector<BankAccount> getBankAccounts(AccountSerializer serializer);
};

