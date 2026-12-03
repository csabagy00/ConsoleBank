#pragma once
#include <string>

class BankAccount
{
private:
	std::string ownerName;
	double balance;
	void writeOutNewBalance() const;

public:
	BankAccount(std::string name);

	double getBalance() const;
	void deposit(double amount);
	void withdraw(double amount);
	void displayInfo() const;
};

