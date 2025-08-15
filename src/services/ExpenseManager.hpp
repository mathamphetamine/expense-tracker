#pragma once

#include "../domain/Expense.hpp"
#include "../storage/ExpenseStore.hpp"
#include <string>
#include <vector>

enum class SortField {
    DATE,
    AMOUNT
};

enum class SortOrder {
    ASC,
    DESC
};

struct FilterOptions {
    int month = 0;  // 0 means no filter
    int year = 0;   // 0 means no filter
    std::string category;
};

struct SortOptions {
    SortField field = SortField::DATE;
    SortOrder order = SortOrder::ASC;
};

class ExpenseManager {
private:
    std::vector<Expense> expenses;
    int nextId;
    ExpenseStore store;
    
    // Helper methods
    void loadData();
    void saveData();
    std::vector<Expense> filterExpenses(const FilterOptions& filter) const;
    void sortExpenses(std::vector<Expense>& expenses, const SortOptions& sort) const;

public:
    ExpenseManager();
    explicit ExpenseManager(const std::string& dbPath);
    
    // CRUD operations
    int add(const std::string& date, const std::string& description, 
            const std::string& category, double amount);
    bool update(int id, const std::string& date, const std::string& description, 
                const std::string& category, double amount);
    bool remove(int id);
    
    // Query operations
    std::vector<Expense> list(const FilterOptions& filter = {}, 
                              const SortOptions& sort = {}) const;
    double total(const FilterOptions& filter = {}) const;
    
    // Export functionality
    void exportCsv(const std::string& outPath, const FilterOptions& filter = {}) const;
    
    // Get expense by ID
    const Expense* getById(int id) const;
}; 