#pragma once
#include <vector>
#include "Transaction.h"
#include "BankAccount.h"

static class TransactionMenu
{
private:
	static std::vector<Transaction> filterTransactions(std::vector<Transaction>& all, TransactionType transactionType);
	static bool CheckIfAnyTransaction(std::vector<Transaction> transactions);

public:
	static void transactionsMenu(BankAccount& account);
};
