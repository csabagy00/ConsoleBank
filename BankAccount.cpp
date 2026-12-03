#include "BankAccount.h"
#include <iostream>

BankAccount::BankAccount(const std::string name) : ownerName(name), balance(0) {}

double BankAccount::getBalance() const{
	return balance;
}

void BankAccount::deposit(double amount) {
	if (balance <= 0)
	{
		std::cout << "Invalid withraval amount!\n\n";
		return;
	}

	balance += amount;
	writeOutNewBalance();
}

void BankAccount::withdraw(double amount) {
	if (amount > balance)
		std::cout << "Cannot withraw more amount than " << balance << "\n\n";
	else if (balance <= 0)
		std::cout << "Invalid withraval amount!\n\n";
	else 
	{
		balance -= amount;
		writeOutNewBalance();
	}
}

void BankAccount::displayInfo() const {
	std::cout << "Owner name : " << ownerName << "\n";
	std::cout << "Current balance: " << balance << "\n\n";
}

void BankAccount::writeOutNewBalance() const {
	std::cout << "New balance: " << balance << "\n\n";
}