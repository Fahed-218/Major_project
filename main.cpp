#include <iostream>
#include <memory>
#include "FinanceManager.h"
#include "Account.h"
#include "Transaction.h"
#include "Category.h"
using namespace std;

int main() {
  Category food(1, "Food");

    auto checking = make_unique<Account>("Checking", 500.0);
    checking->addTransaction(Transaction(1, -50.0, "2026-11-05", "Groceries", &food));
    checking->addTransaction(Transaction(2, 2000.0, "2026-11-01", "Paycheck", nullptr));

    FinanceManager fm;
    fm.addAccount(std::move(checking));
    fm.printMonthlyReport();
    return 0;
};
