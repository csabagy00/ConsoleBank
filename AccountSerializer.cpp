#include "AccountSerializer.h"
#include <nlohmann/json.hpp>

json AccountSerializer::transactionToJson(Transaction& transaction) {
	json j;

	j["type"] = transaction.getType() == TransactionType::Deposit ? "Deposit" : "Withdrawal";
	j["amount"] = transaction.getAmount();

	return j;
}

json AccountSerializer::accountToJson(BankAccount& account) {
	json j;

	j["name"] = account.getOwnerName();
	j["balance"] = account.getBalance();
	j["transactions"] = nlohmann::json::array();

	for (Transaction& transaction : account.getTransactions())
		j["transactions"].push_back(transactionToJson(transaction));

	return j;
}

Transaction AccountSerializer::transactionFromJson(json& j) {

	TransactionType type = j.at("type") == "Deposit" ? TransactionType::Deposit : TransactionType::Withdrawal;
	double amount = j.at("amount");

	return Transaction(type, amount);
}

AccountInfo AccountSerializer::accountFromJson(json& j) {
	AccountInfo info{};

	info.name = j["name"];
	info.balance = j["balance"];

	for (auto& transaction : j.at("transactions")) {
		info.transactions.push_back(transactionFromJson(transaction));
	};

	return info;
}

void AccountSerializer::saveAccount(BankAccount& account) {
	json j;
	json loggedAccount = accountToJson(account);
	json accounts;

	std::ifstream loadfile("accounts.json");

	if (loadfile.is_open()) {
		loadfile >> accounts;
		loadfile.close();

		if (accounts.contains("accounts")) {
			for (json& acc : accounts.at("accounts")) {
				if (acc.at("name") != loggedAccount["name"])
					j["accounts"].push_back(acc);
				else
					j["accounts"].push_back(loggedAccount);
			}

			bool accountExists = std::any_of(
				j["accounts"].begin(),
				j["accounts"].end(),
				[&loggedAccount](json& account) {
					return account["name"] == loggedAccount["name"];
				}
			);

			if (!accountExists) 
				j["accounts"].push_back(loggedAccount);
		}
	}
	else
	{
		j["accounts"] = nlohmann::json::array();
		j["accounts"].push_back(loggedAccount);
	}

	std::ofstream file("accounts.json");
	file << j.dump(4);
}

std::vector<AccountInfo> AccountSerializer::loadAccount() {
	std::vector<AccountInfo> infos{};

	std::ifstream file("accounts.json");

	if (!file.is_open())
		return infos;

	json j;
	file >> j;

	for (json& info : j.at("accounts")) {
		infos.push_back(accountFromJson(info));
	}

	return infos;
}