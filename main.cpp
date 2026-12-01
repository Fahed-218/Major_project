#include <iostream>
#include "SavingsGoal.h"
using namespace std;

int main() {
  SavingsGoal goal("Car", 23000.0,"2027-09-01");
  goal.contribute(500.0);
  goal.display();
  goal.contribute(2900.0);
  goal.display();
  goal.Reminder();
  cout <<"Remaining: $ "<< goal.getRemaining() << endl;
  cout <<"Goal Reached ? "<< (goal.isReached() ? "Yes" : "No")<< endl;
    return 0;
    };
