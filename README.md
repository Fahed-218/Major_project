# Personal Finance Manager

A C++ program that helps people track accounts, budgets and savings goals.

## Class Diagram

```mermaid
classDiagram
class Account {
        #string name
        #double balance
        #vector~Transaction~ transactions
        +addTransaction(t)
        +getBalance() double
        +totalSpentInCategory(c) double
    }
class Budget {
        -Category* category
        -double monthlyLimit
        +remaining(account) double
        +isExceeded(account) bool
    }
