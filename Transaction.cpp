#include "Transaction.h"

Transaction::Transaction(int id, double amount, const std::string& date,
                         const std::string& note, const Category* category)
    : id(id), amount(amount), date(date), note(note), category(category) {}

double Transaction::getAmount() const { return amount; }
std::string Transaction::getDate() const { return date; }
bool Transaction::isExpense() const { return amount < 0; }
const Category* Transaction::getCategory() const {
    return category;
}