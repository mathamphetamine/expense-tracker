#pragma once

#include "../services/ExpenseManager.hpp"
#include <string>
#include <vector>

enum class Command {
    ADD,
    UPDATE,
    DELETE,
    LIST,
    SUMMARY,
    EXPORT,
    HELP,
    UNKNOWN
};

struct CliArgs {
    Command command = Command::UNKNOWN;
    std::string description;
    std::string date;
    std::string category;
    std::string outPath;
    double amount = 0.0;
    int id = 0;
    int month = 0;
    int year = 0;
    std::string sortField;
    bool sortDesc = false;
};

class Cli {
private:
    ExpenseManager manager;
    
    // Helper methods
    void printUsage() const;
    void printHelp() const;
    void printExpenseList(const std::vector<Expense>& expenses) const;
    void printSummary(double total, const FilterOptions& filter) const;
    
    // Command handlers
    void handleAdd(const CliArgs& args);
    void handleUpdate(const CliArgs& args);
    void handleDelete(const CliArgs& args);
    void handleList(const CliArgs& args);
    void handleSummary(const CliArgs& args);
    void handleExport(const CliArgs& args);

public:
    Cli();
    explicit Cli(const std::string& dbPath);
    
    // Parse command line arguments and execute command
    int run(int argc, char* argv[]);
}; 