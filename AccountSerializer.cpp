#include "AccountSerializer.h"
#include <nlohmann/json.hpp>

json AccountSerializer::transactionToJson(Transaction& transaction) {
	json j;

	j["type"] = transaction.getType() == TransactionType::Deposit ? "Deposit" : "Withdrawal";
	j["amount"] = transaction.getAmount();

	return j;
}

Transaction AccountSerializer::transactionFromJson(json& j) {

	TransactionType type = j.at("type") == "Deposit" ? TransactionType::Deposit : TransactionType::Withdrawal;
	double amount = j.at("amount");

	return Transaction(type, amount);
}

void AccountSerializer::saveAccount(BankAccount& account) {
	json j;

	j["name"] = account.getOwnerName();
	j["balance"] = account.getBalance();
	j["transactions"] = nlohmann::json::array();

	for (Transaction& transaction : account.getTransactions()) 
		j["transactions"].push_back(transactionToJson(transaction));
	
	std::ofstream file("account.json");

	if (file.is_open())
		file << j.dump(4);
}

AccountInfo AccountSerializer::loadAccount() {
	AccountInfo info{};

	std::ifstream file("account.json");

	if (!file.is_open())
		return info;

	json j;
	file >> j;

	info.name = j["name"];
	info.balance = j["balance"];

	for (auto& transaction : j.at("transactions")) {
		info.transactions.push_back(transactionFromJson(transaction));
	};

	return info;
}