#include"FinanceManager.h"
#include <iostream>
#include <string>
#include <utility>
using namespace std;


void FinanceManager::addAccount(std::unique_ptr<Account> account) {
    accounts.push_back(std::move(account));
}

void FinanceManager::printMonthlyReport() const {
  int month;
  int year;
  std::cout << "Choose month (1-12): ";
  std::cin >> month;
  std::cout << "Enter year: ";
  std::cin >> year;

double totalExpense = 0.0;
double totalIncome = 0.0;

for ( const auto& account : accounts){

   for ( const auto& transaction : account->getTransactions()) {

        std::string date = transaction.getDate();
        int transactionMonth = std::stoi(date.substr(5, 2));
        int transactionYear = std::stoi(date.substr(0, 4));

if (transactionMonth == month && transactionYear == year){

     if(transaction.isExpense()){
       totalExpense += -transaction.getAmount();
     }
    else {
      totalIncome += transaction.getAmount();
    }
}
   }
}
    std::cout <<"\n*************************MONTHLY REPORT*************************\n";
    std::cout << "\n REPORT DATE: " << month <<"/" << year;
    std::cout << "\n Total Income: "<< totalIncome;
    std::cout << "\n Total Expenses: "<< totalExpense;
    std::cout << "\n Total Savings: "<< totalincome - totalExpense;
    std::cout <<"\n****************************************************************\n";
    
   
}
