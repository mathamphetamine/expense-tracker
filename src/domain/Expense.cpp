#include "Expense.hpp"
#include "../util/DateUtil.hpp"
#include <stdexcept>

Expense::Expense(int id, const std::string& date, const std::string& description, 
                 const std::string& category, double amount) 
    : id(id), date(date), description(description), category(category), amount(amount) {
    
    if (id <= 0) {
        throw std::invalid_argument("Expense ID must be positive");
    }
    
    if (!DateUtil::isValidYMD(date)) {
        throw std::invalid_argument("Invalid date format. Use YYYY-MM-DD");
    }
    
    if (!isValidDescription(description)) {
        throw std::invalid_argument("Description cannot be empty");
    }
    
    if (!isValidAmount(amount)) {
        throw std::invalid_argument("Amount must be positive");
    }
}

void Expense::update(const std::string& newDate, const std::string& newDescription, 
                     const std::string& newCategory, double newAmount) {
    
    if (!newDate.empty() && !DateUtil::isValidYMD(newDate)) {
        throw std::invalid_argument("Invalid date format. Use YYYY-MM-DD");
    }
    
    if (!newDescription.empty() && !isValidDescription(newDescription)) {
        throw std::invalid_argument("Description cannot be empty");
    }
    
    if (newAmount > 0 && !isValidAmount(newAmount)) {
        throw std::invalid_argument("Amount must be positive");
    }
    
    if (!newDate.empty()) date = newDate;
    if (!newDescription.empty()) description = newDescription;
    if (!newCategory.empty()) category = newCategory;
    if (newAmount > 0) amount = newAmount;
}

bool Expense::isValidAmount(double amount) {
    return amount > 0.0;
}

bool Expense::isValidDescription(const std::string& description) {
    return !description.empty() && description.find_first_not_of(" \t\n\r") != std::string::npos;
} 