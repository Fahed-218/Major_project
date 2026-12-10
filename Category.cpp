#include "Category.h"

Category::Category(int id, const std::string& name) : id(id), name(name) {}
std::string Category::getName() const {
    return name;
}