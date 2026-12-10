#include "FinanceManager.h"
#include <iostream>
#include <string>
#include <map>
#include <utility>
using namespace std;

FinanceManager::FinanceManager(const string& dataFile) : storage(dataFile) {}

void FinanceManager::addAccount(unique_ptr<Account> account) {
    accounts.push_back(std::move(account));
}

void FinanceManager::printMonthlyReport() const {
    int month;
    int year;
    cout << "Choose month (1-12): ";
    cin >> month;
    cout << "Enter year: ";
    cin >> year;

    if (month < 1 || month > 12) {
        cout << "Invalid month. Enter a number from 1 to 12.\n";
        return;
    }

    double totalExpense = 0.0;
    double totalIncome = 0.0;
    map<string, double> spentByCategory;

    for (const auto& account : accounts) {
        for (const auto& transaction : account->getTransactions()) {

            string date = transaction.getDate();   // expects "YYYY-MM-DD"
            int transactionYear  = stoi(date.substr(0, 4));
            int transactionMonth = stoi(date.substr(5, 2));

            if (transactionMonth == month && transactionYear == year) {
                if (transaction.isExpense()) {
                    totalExpense += -transaction.getAmount();
                    if (transaction.getCategory() != nullptr) {
                        spentByCategory[transaction.getCategory()->getName()] += -transaction.getAmount();
                    }
                } else {
                    totalIncome += transaction.getAmount();
                }
            }
        }
    }

    cout << "\n*************************MONTHLY REPORT*************************\n";
    cout << "\n REPORT DATE: " << month << "/" << year;
    cout << "\n Total Income: " << totalIncome;
    cout << "\n Total Expenses: " << totalExpense;
    cout << "\n Total Savings: " << totalIncome - totalExpense;
    cout << "\n\n Spending by category:";
    if (spentByCategory.empty()) {
        cout << "\n   (no categorized expenses)";
    }
    for (const auto& entry : spentByCategory) {
        cout << "\n   " << entry.first << ": $" << entry.second;
    }
    cout << "\n****************************************************************\n";
}