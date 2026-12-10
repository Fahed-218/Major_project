#pragma once
#include <string>
#include "Category.h"
#include "Account.h"

class Budget {
private:
    const Category* category;
    double monthlyLimit;

    double spent(const Account& account, const std::string& month) const;

public:
    Budget(const Category* category, double monthlyLimit);
    double getLimit() const;
    double remaining(const Account& account, const std::string& month = "") const;
    bool isExceeded(const Account& account, const std::string& month = "") const;
    void printStatus(const Account& account, const std::string& month) const;
};