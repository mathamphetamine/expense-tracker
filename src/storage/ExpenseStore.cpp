#include "ExpenseStore.hpp"
#include "../util/Format.hpp"
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <sys/stat.h>
#include <unistd.h>

ExpenseStore::ExpenseStore() : dbPath(getDefaultDbPath()) {
    ensureDirectoryExists();
}

ExpenseStore::ExpenseStore(const std::string& dbPath) : dbPath(dbPath) {
    ensureDirectoryExists();
}

std::string ExpenseStore::getDefaultDbPath() {
    const char* envPath = std::getenv("EXPENSE_TRACKER_DB");
    if (envPath) {
        return envPath;
    }
    
    const char* homeDir = std::getenv("HOME");
    if (!homeDir) {
        throw std::runtime_error("HOME environment variable not set");
    }
    
    return std::string(homeDir) + "/.expense_tracker/expenses.csv";
}

void ExpenseStore::ensureDirectoryExists() const {
    std::string dir = dbPath.substr(0, dbPath.find_last_of('/'));
    if (!dir.empty()) {
        mkdir(dir.c_str(), 0755);
    }
}

std::vector<Expense> ExpenseStore::loadAll() const {
    std::vector<Expense> expenses;
    std::ifstream file(dbPath);
    
    if (!file.is_open()) {
        return expenses; // Return empty vector if file doesn't exist
    }
    
    std::string line;
    // Skip header
    std::getline(file, line);
    
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        
        std::istringstream iss(line);
        std::string idStr, date, description, category, amountStr;
        
        if (std::getline(iss, idStr, ',') &&
            std::getline(iss, date, ',') &&
            std::getline(iss, description, ',') &&
            std::getline(iss, category, ',') &&
            std::getline(iss, amountStr)) {
            
            try {
                int id = std::stoi(idStr);
                double amount = std::stod(amountStr);
                
                // Handle quoted fields
                if (description.front() == '"' && description.back() == '"') {
                    description = description.substr(1, description.length() - 2);
                }
                if (category.front() == '"' && category.back() == '"') {
                    category = category.substr(1, category.length() - 2);
                }
                
                expenses.emplace_back(id, date, description, category, amount);
            } catch (const std::exception& e) {
                std::cerr << "Warning: Skipping invalid line: " << line << std::endl;
            }
        }
    }
    
    return expenses;
}

void ExpenseStore::saveAll(const std::vector<Expense>& expenses, int /* nextId */) const {
    std::ofstream file(dbPath);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open database file for writing: " + dbPath);
    }
    
    // Write header
    file << "id,date,description,category,amount\n";
    
    // Write expenses
    for (const auto& expense : expenses) {
        file << expense.getId() << ","
             << expense.getDate() << ","
             << Format::escapeCsvField(expense.getDescription()) << ","
             << Format::escapeCsvField(expense.getCategory()) << ","
             << Format::formatAmount(expense.getAmount()) << "\n";
    }
}

int ExpenseStore::loadNextIdOrDefault() const {
    auto expenses = loadAll();
    if (expenses.empty()) {
        return 1;
    }
    
    int maxId = 0;
    for (const auto& expense : expenses) {
        if (expense.getId() > maxId) {
            maxId = expense.getId();
        }
    }
    return maxId + 1;
} 