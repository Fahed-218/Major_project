#include "Budget.h"
#include <iostream>


void Budget::printStatus(const Account& account, const std::string& month) const {
    std::cout << "Budget for " << month << "\n";
    std::cout << "Limit: $" << getLimit() << "\n";
    std::cout << "Remaining: $" << remaining(account, month) << "\n";
    if (isExceeded(account, month)) {
        std::cout << "Budget exceeded by $" << -remaining(account, month) << "\n";
    } else {
        std::cout << "Within budget.\n";
    }
}

Budget::Budget(const Category* category, double monthlyLimit)
    : category(category), monthlyLimit(monthlyLimit) {}

double Budget::getLimit() const {
    return monthlyLimit;
}

double Budget::spent(const Account& account, const std::string& month) const {
    double total = 0.0;
    for (const auto& t : account.getTransactions()) {
        bool sameMonth = month.empty() || t.getDate().substr(0, 7) == month;
        if (t.isExpense() && t.getCategory() == category && sameMonth) {
            total += -t.getAmount();
        }
    }
    return total;
}

double Budget::remaining(const Account& account, const std::string& month) const {
    return monthlyLimit - spent(account, month);
}

bool Budget::isExceeded(const Account& account, const std::string& month) const {
    return spent(account, month) > monthlyLimit;
}