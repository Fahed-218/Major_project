#include "Account.h"

Account::Account(const std::string& name, double balance)
    : name(name), balance(balance) {}

void Account::addTransaction(const Transaction& t) {
    transactions.push_back(t);
    balance += t.getAmount();
}

const std::vector<Transaction>& Account::getTransactions() const {
    return transactions;
}
double Account::getBalance() const {
    return balance;
}