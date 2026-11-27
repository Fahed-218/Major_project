#include "SavingsGoal.h"
#include <iostream>
#include <stdexcept>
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
string SavingsGoal::getDeadline() const {
    return deadline;
}

