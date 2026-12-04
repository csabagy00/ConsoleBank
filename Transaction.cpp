#include "Transaction.h"
#include <iostream>

Transaction::Transaction(TransactionType type, double amount) : type(type), amount(amount) { }

void Transaction::display() {
	std::string typeString = this->type == TransactionType::Deposit ? "Deposit" : "Withdrawal";

	if (type == TransactionType::Deposit)
		std::cout << "Transaction type: " << typeString << " | Amount: " << amount << "\n";

	if (type == TransactionType::Withdrawal)
		std::cout << "Transaction type: " << typeString << " | Amount: -" << amount << "\n";
}

TransactionType Transaction::getType() {
	return type;
}

double Transaction::getAmount() {
	return amount;
}