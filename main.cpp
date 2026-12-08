#include <iostream>
#include "SavingsGoal.h"
using namespace std;

int main() {
  SavingsGoal goal("Car", 23000.0,"2027-09-01");
  goal.contribute();
  goal.display();
  goal.Reminder();
};
