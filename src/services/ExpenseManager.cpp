#include "ExpenseManager.hpp"
#include "../util/DateUtil.hpp"
#include "../util/Format.hpp"
#include <algorithm>
#include <fstream>
#include <iostream>
#include <stdexcept>

ExpenseManager::ExpenseManager() : nextId(1) {
    loadData();
}

ExpenseManager::ExpenseManager(const std::string& dbPath) : nextId(1), store(dbPath) {
    loadData();
}

void ExpenseManager::loadData() {
    expenses = store.loadAll();
    nextId = store.loadNextIdOrDefault();
}

void ExpenseManager::saveData() {
    store.saveAll(expenses, nextId);
}

int ExpenseManager::add(const std::string& date, const std::string& description, 
                        const std::string& category, double amount) {
    std::string actualDate = date.empty() ? DateUtil::today() : date;
    std::string actualCategory = category.empty() ? "Uncategorized" : category;
    
    Expense expense(nextId, actualDate, description, actualCategory, amount);
    expenses.push_back(expense);
    
    int addedId = nextId;
    nextId++;
    saveData();
    
    return addedId;
}

bool ExpenseManager::update(int id, const std::string& date, const std::string& description, 
                           const std::string& category, double amount) {
    for (auto& expense : expenses) {
        if (expense.getId() == id) {
            expense.update(date, description, category, amount);
            saveData();
            return true;
        }
    }
    return false;
}

bool ExpenseManager::remove(int id) {
    auto it = std::find_if(expenses.begin(), expenses.end(),
                          [id](const Expense& e) { return e.getId() == id; });
    
    if (it != expenses.end()) {
        expenses.erase(it);
        saveData();
        return true;
    }
    return false;
}

std::vector<Expense> ExpenseManager::list(const FilterOptions& filter, 
                                          const SortOptions& sort) const {
    auto filtered = filterExpenses(filter);
    sortExpenses(filtered, sort);
    return filtered;
}

double ExpenseManager::total(const FilterOptions& filter) const {
    auto filtered = filterExpenses(filter);
    double sum = 0.0;
    for (const auto& expense : filtered) {
        sum += expense.getAmount();
    }
    return sum;
}

void ExpenseManager::exportCsv(const std::string& outPath, const FilterOptions& filter) const {
    auto filtered = filterExpenses(filter);
    
    std::ofstream file(outPath);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file for writing: " + outPath);
    }
    
    // Write header
    file << "id,date,description,category,amount\n";
    
    // Write expenses
    for (const auto& expense : filtered) {
        file << expense.getId() << ","
             << expense.getDate() << ","
             << Format::escapeCsvField(expense.getDescription()) << ","
             << Format::escapeCsvField(expense.getCategory()) << ","
             << Format::formatAmount(expense.getAmount()) << "\n";
    }
}

const Expense* ExpenseManager::getById(int id) const {
    for (const auto& expense : expenses) {
        if (expense.getId() == id) {
            return &expense;
        }
    }
    return nullptr;
}

std::vector<Expense> ExpenseManager::filterExpenses(const FilterOptions& filter) const {
    std::vector<Expense> result;
    
    for (const auto& expense : expenses) {
        bool include = true;
        
        // Filter by month
        if (filter.month > 0) {
            int expenseMonth = DateUtil::monthOf(expense.getDate());
            if (expenseMonth != filter.month) {
                include = false;
            }
        }
        
        // Filter by year
        if (filter.year > 0) {
            int expenseYear = DateUtil::yearOf(expense.getDate());
            if (expenseYear != filter.year) {
                include = false;
            }
        }
        
        // Filter by category
        if (!filter.category.empty()) {
            if (expense.getCategory() != filter.category) {
                include = false;
            }
        }
        
        if (include) {
            result.push_back(expense);
        }
    }
    
    return result;
}

void ExpenseManager::sortExpenses(std::vector<Expense>& expenses, 
                                  const SortOptions& sort) const {
    std::sort(expenses.begin(), expenses.end(), 
              [&sort](const Expense& a, const Expense& b) {
        bool result;
        
        if (sort.field == SortField::DATE) {
            result = a.getDate() < b.getDate();
        } else { // SortField::AMOUNT
            result = a.getAmount() < b.getAmount();
        }
        
        return sort.order == SortOrder::ASC ? result : !result;
    });
} 