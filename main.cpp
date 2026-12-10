#include <iostream>
#include "Budget.h"
#include "Account.h"
#include "Transaction.h"
#include "Category.h"
using namespace std;

int main() {
    Category food(1, "Food");
    Category fun(2, "Fun");

    Account checking("Checking", 1000.0);
    checking.addTransaction(Transaction(1, -120.0, "2026-11-03", "Groceries", &food));
    checking.addTransaction(Transaction(2, -130.0, "2026-11-15", "Dinner out", &food));
    checking.addTransaction(Transaction(3, -30.0,  "2026-11-20", "Movie", &fun));
    checking.addTransaction(Transaction(4, -90.0,  "2026-10-10", "Old groceries", &food));

    Budget foodBudget(&food, 200.0);
    string month = "2026-11";
    foodBudget.printStatus(checking, "2026-11");

    return 0;
} 