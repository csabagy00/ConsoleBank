#include "BankAccount.h"
#include <iostream>

BankAccount::BankAccount(const std::string name) : ownerName(name), balance(0), transactions() {}
BankAccount::BankAccount(const std::string name, double balance) : ownerName(name), balance(balance), transactions() {}

std::string BankAccount::getOwnerName() {
	return ownerName;
}

double BankAccount::getBalance() const{
	return balance;
}

void BankAccount::deposit(double amount) {
	if (amount <= 0)
	{
		std::cout << "Invalid withraval amount!\n\n";
		return;
	}

	balance += amount;
	transactions.emplace_back(TransactionType::Deposit, amount);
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
		transactions.emplace_back(TransactionType::Withdrawal, amount);
		writeOutNewBalance();
	}
}

std::vector<Transaction> BankAccount::getTransactions() {
	return transactions;
}

void BankAccount::displayInfo() const {
	std::cout << "Owner name : " << ownerName << "\n";
	std::cout << "Current balance: " << balance << "\n\n";
}

void BankAccount::writeOutNewBalance() const {
	std::cout << "New balance: " << balance << "\n\n";
}

void BankAccount::setTransactions(std::vector<Transaction> list) {
	transactions = list;
}