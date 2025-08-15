#pragma once

#include "../domain/Expense.hpp"
#include <string>
#include <vector>

class ExpenseStore {
private:
    std::string dbPath;
    
    // Get default database path
    static std::string getDefaultDbPath();
    
    // Ensure directory exists
    void ensureDirectoryExists() const;

public:
    ExpenseStore();
    explicit ExpenseStore(const std::string& dbPath);
    
    // Load all expenses from CSV
    std::vector<Expense> loadAll() const;
    
    // Save all expenses to CSV
    void saveAll(const std::vector<Expense>& expenses, int nextId) const;
    
    // Load next ID from file or return default
    int loadNextIdOrDefault() const;
    
    // Get database path
    const std::string& getDbPath() const { return dbPath; }
}; 