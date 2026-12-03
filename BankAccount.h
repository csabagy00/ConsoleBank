#pragma once
#include <string>
#include <vector>
#include "Transaction.h"

class BankAccount
{
private:
	std::string ownerName;
	double balance;
	std::vector<Transaction> transactions;
	void writeOutNewBalance() const;

public:
	BankAccount(std::string name);

	double getBalance() const;
	void deposit(double amount);
	void withdraw(double amount);
	std::vector<Transaction> getTransactions();
	void displayInfo() const;
};

