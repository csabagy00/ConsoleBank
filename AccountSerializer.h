#pragma once
#include <fstream>
#include <nlohmann/json.hpp>
#include "Transaction.h"
#include "BankAccount.h"
#include "AccountInfo.h"

using json = nlohmann::json;

class AccountSerializer
{
public:
	json transactionToJson(Transaction& transaction);
	json accountToJson(BankAccount& account);
	Transaction transactionFromJson(json& j);
	AccountInfo accountFromJson(json& j);
	void saveAccount(BankAccount& account);
	std::vector<AccountInfo> loadAccount();
};

