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
	Transaction transactionFromJson(json& j);
	void saveAccount(BankAccount& account);
	AccountInfo loadAccount();
};

