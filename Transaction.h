#pragma once
#include <string>

enum class TransactionType {
	Deposit,
	Withdrawal
};

class Transaction
{
private:
	TransactionType type;
	double amount;

public:
	Transaction(TransactionType type, double amount);

	void display();
	TransactionType getType();
	double getAmount();
};