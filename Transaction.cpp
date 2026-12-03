#include "Transaction.h"
#include <iostream>

Transaction::Transaction(std::string type, double amount) : type(type), amount(amount) { }

void Transaction::display() {
	std::cout << "Transaction type: " << type << " | Amount: " << amount << "\n";
}
