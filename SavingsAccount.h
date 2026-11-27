#pragma once
#include "Account.h"

class SavingsAccount : public Account {
private:
    double interestRate;

public:
    SavingsAccount(const std::string& name, double openingBalance, double interestRate);
    void addTransaction(const Transaction& t) override;
    void applyMonthlyInterest();
};
