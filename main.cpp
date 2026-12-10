#include <iostream>
#include <iomanip>
#include <memory>
#include <string>
#include <vector>
#include "SavingsGoal.h"
#include "FinanceManager.h"
#include "Account.h"
#include "Transaction.h"
#include "Category.h"
#include "Budget.h"
using namespace std;


bool readNumber(double& value) {
    cin >> value;
    if (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        return false;
    }
    return true;
}


void listGoals(const vector<SavingsGoal>& goals) {
    for (size_t i = 0; i < goals.size(); i++) {
        cout << "  " << (i + 1) << ". " << goals[i].getName() << "\n";
    }
}

int main() {

    Category food(1, "Food");
    Category fun(2, "Fun");
    Category transport(3, "Transport");
    Category salary(4, "Salary");
    Category* categories[] = { &food, &fun, &transport, &salary };
    const int categoryCount = 4;

   
    auto checking = make_unique<Account>("Checking", 0.0);
    Account* checkingPtr = checking.get();
    FinanceManager fm("data.txt");
    fm.addAccount(std::move(checking));

    vector<SavingsGoal> goals; 
    Budget foodBudget(&food, 200.0);

    int nextId = 1;
    
    int choice = -1;
    while (choice != 0) {
        cout << "\n===== PERSONAL FINANCE MANAGER =====\n";
        cout << "1. Add expense\n";
        cout << "2. Add income\n";
        cout << "3. Monthly report\n";
        cout << "4. Add savings goal\n";
        cout << "5. Contribute to a savings goal\n";
        cout << "6. View savings goals\n";
        cout << "7. Food budget check\n";
        cout << "8. View balance\n";
        cout << "0. Exit\n";
        cout << "Choose: ";
        cin >> choice;
        if (cin.fail()) { 
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Please type a number.\n";
            choice = -1;
            continue;
        }

        if (choice == 1 || choice == 2) {
            double amount;
            string date, note;
            int categoryChoice;

            cout << "Amount: $";
            if (!readNumber(amount)) {
                cout << "Invalid amount, nothing was added.\n";
                continue;
            }
            cout << "Date (YYYY-MM-DD): ";
            cin >> date;

            cout << "Categories:\n";
            for (int i = 0; i < categoryCount; i++) {
                cout << "  " << (i + 1) << ". " << categories[i]->getName() << "\n";
            }
            cout << "Pick a category number: ";
            cin >> categoryChoice;
            if (cin.fail()) {
                cin.clear();
                categoryChoice = 0;
            }

            cin.ignore(1000, '\n');
            cout << "Note: ";
            getline(cin, note);

            if (amount <= 0 || categoryChoice < 1 || categoryChoice > categoryCount) {
                cout << "Invalid input, nothing was added.\n";
            } else {
                double signedAmount = (choice == 1) ? -amount : amount;   // expenses are negative
                checkingPtr->addTransaction(
                    Transaction(nextId++, signedAmount, date, note, categories[categoryChoice - 1]));
                cout << (choice == 1 ? "Expense" : "Income") << " added.\n";
            }
        }
        else if (choice == 3) {
            fm.printMonthlyReport();
        }
        else if (choice == 4) {
            string name, deadline;
            double target;

            cin.ignore(1000, '\n');
            cout << "Goal name: ";
            getline(cin, name);
            cout << "Target amount: $";
            if (!readNumber(target) || target <= 0) {
                cout << "Target must be a number above 0. Goal not created.\n";
                continue;
            }
            cout << "Deadline (YYYY-MM-DD): ";
            cin >> deadline;

            goals.push_back(SavingsGoal(name, target, deadline));
            cout << "Goal \"" << name << "\" created.\n";
        }
        else if (choice == 5) {
            if (goals.empty()) {
                cout << "You have no savings goals yet. Add one with option 4.\n";
                continue;
            }
            cout << "Which goal?\n";
            listGoals(goals);
            cout << "Pick a number: ";
            double pick;
            if (!readNumber(pick) || pick < 1 || pick > goals.size()) {
                cout << "Invalid choice.\n";
                continue;
            }
            double amount;
            cout << "Amount to add: $";
            if (!readNumber(amount) || amount <= 0) {
                cout << "Amount must be a number above 0.\n";
                continue;
            }
            SavingsGoal& chosen = goals[(int)pick - 1];
            chosen.contribute(amount);
            chosen.display();
            chosen.Reminder();
        }
        else if (choice == 6) {
            if (goals.empty()) {
                cout << "You have no savings goals yet. Add one with option 4.\n";
                continue;
            }
            cout << "Which goal do you want to see?\n";
            cout << "  0. Show all\n";
            listGoals(goals);
            cout << "Pick a number: ";
            double pick;
            if (!readNumber(pick) || pick < 0 || pick > goals.size()) {
                cout << "Invalid choice.\n";
                continue;
            }
            cout << "\n";
            if (pick == 0) {
                for (const auto& g : goals) {
                    g.display();
                    g.Reminder();
                }
            } else {
                const SavingsGoal& g = goals[(int)pick - 1];
                g.display();
                g.Reminder();
            }
        }
        else if (choice == 7) {
            string month;
            cout << "Month to check (YYYY-MM): ";
            cin >> month;
            cout << "Limit: $" << foodBudget.getLimit() << "\n";
            cout << "Remaining: $" << foodBudget.remaining(*checkingPtr, month) << "\n";
            if (foodBudget.isExceeded(*checkingPtr, month)) {
                cout << "Budget exceeded by $" << -foodBudget.remaining(*checkingPtr, month) << "\n";
            } else {
                cout << "Within budget.\n";
            }
        }
        else if (choice == 8) {
            cout << fixed << setprecision(2);
            cout << "Current balance: $" << checkingPtr->getBalance() << "\n";
        }
    }
    cout << "Goodbye!\n";
    return 0;
}