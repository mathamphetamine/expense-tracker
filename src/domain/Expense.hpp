#pragma once

#include <string>

class Expense {
private:
    int id;
    std::string date;
    std::string description;
    std::string category;
    double amount;

public:
    // Constructor with validation
    Expense(int id, const std::string& date, const std::string& description, 
            const std::string& category, double amount);
    
    // Getters (const-correct)
    int getId() const { return id; }
    const std::string& getDate() const { return date; }
    const std::string& getDescription() const { return description; }
    const std::string& getCategory() const { return category; }
    double getAmount() const { return amount; }
    
    // Update method with validation
    void update(const std::string& newDate, const std::string& newDescription, 
                const std::string& newCategory, double newAmount);
    
    // Validation helper
    static bool isValidAmount(double amount);
    static bool isValidDescription(const std::string& description);
}; 