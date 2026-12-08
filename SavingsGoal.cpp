#include "SavingsGoal.h"
#include <iostream>
#include <stdexcept>
#include <iomanip>
using namespace std;


SavingsGoal::SavingsGoal(const std::string &name, double target, const std::string& deadline):name(name), targetAmount(target), savedAmount(0.0),deadline(deadline){
if (target <= 0.0){
    throw invalid_argument ("enter amount above 0");
}
}
void SavingsGoal::contribute(double amount){
if (amount <= 0){    
   throw invalid_argument ("contribution must be greater than 0");
}
savedAmount += amount;
    }
double SavingsGoal::percentComplete() const {
  return (savedAmount / targetAmount) * 100;
      }
bool SavingsGoal::isReached() const {
    return savedAmount >= targetAmount;
}
double SavingsGoal::getRemaining() const {
    return targetAmount - savedAmount;
}
string SavingsGoal::getName() const{
    return name;
}
void SavingsGoal::display () const{
    cout << fixed << setprecision(2) << name << ": $" << savedAmount << " of $" << targetAmount << " (" << percentComplete() << "%)" << "\n" << "Deadline: " << deadline << "\n";
}
void SavingsGoal::Reminder() const {
    if ( percentComplete() > 50) {
        cout << "Congrats, you are more than halfway to your GOAL!";
    }
}
string SavingsGoal::getDeadline() const {
    return deadline;
}

