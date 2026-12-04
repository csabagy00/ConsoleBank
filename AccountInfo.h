#pragma once
#include <string>
#include <vector>
#include "Transaction.h"

struct AccountInfo
{
    std::string name;
    double balance;
    std::vector<Transaction> transactions;
};