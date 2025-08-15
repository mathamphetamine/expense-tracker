#include "Cli.hpp"
#include "../util/DateUtil.hpp"
#include "../util/Format.hpp"
#include <algorithm>
#include <iostream>
#include <stdexcept>

Cli::Cli() : manager() {}

Cli::Cli(const std::string& dbPath) : manager(dbPath) {}

int Cli::run(int argc, char* argv[]) {
    if (argc < 2) {
        printUsage();
        return 1;
    }
    
    try {
        CliArgs args;
        std::string command = argv[1];
        
        // Parse command
        if (command == "add") {
            args.command = Command::ADD;
        } else if (command == "update") {
            args.command = Command::UPDATE;
        } else if (command == "delete") {
            args.command = Command::DELETE;
        } else if (command == "list") {
            args.command = Command::LIST;
        } else if (command == "summary") {
            args.command = Command::SUMMARY;
        } else if (command == "export") {
            args.command = Command::EXPORT;
        } else if (command == "--help" || command == "-h") {
            args.command = Command::HELP;
        } else {
            std::cerr << "Unknown command: " << command << std::endl;
            printUsage();
            return 1;
        }
        
        // Parse arguments
        for (int i = 2; i < argc; i++) {
            std::string arg = argv[i];
            
            if (arg == "--description" && i + 1 < argc) {
                args.description = argv[++i];
            } else if (arg == "--amount" && i + 1 < argc) {
                args.amount = std::stod(argv[++i]);
            } else if (arg == "--date" && i + 1 < argc) {
                args.date = argv[++i];
            } else if (arg == "--category" && i + 1 < argc) {
                args.category = argv[++i];
            } else if (arg == "--id" && i + 1 < argc) {
                args.id = std::stoi(argv[++i]);
            } else if (arg == "--month" && i + 1 < argc) {
                args.month = std::stoi(argv[++i]);
            } else if (arg == "--year" && i + 1 < argc) {
                args.year = std::stoi(argv[++i]);
            } else if (arg == "--sort" && i + 1 < argc) {
                args.sortField = argv[++i];
            } else if (arg == "--desc") {
                args.sortDesc = true;
            } else if (arg == "--out" && i + 1 < argc) {
                args.outPath = argv[++i];
            } else if (arg == "csv" && args.command == Command::EXPORT) {
                // This is handled in the export command
            } else {
                std::cerr << "Unknown argument: " << arg << std::endl;
                printUsage();
                return 1;
            }
        }
        
        // Execute command
        switch (args.command) {
            case Command::ADD:
                handleAdd(args);
                break;
            case Command::UPDATE:
                handleUpdate(args);
                break;
            case Command::DELETE:
                handleDelete(args);
                break;
            case Command::LIST:
                handleList(args);
                break;
            case Command::SUMMARY:
                handleSummary(args);
                break;
            case Command::EXPORT:
                handleExport(args);
                break;
            case Command::HELP:
                printHelp();
                break;
            default:
                printUsage();
                return 1;
        }
        
        return 0;
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
}

void Cli::handleAdd(const CliArgs& args) {
    if (args.description.empty()) {
        throw std::invalid_argument("--description is required");
    }
    if (args.amount <= 0) {
        throw std::invalid_argument("--amount must be positive");
    }
    
    int id = manager.add(args.date, args.description, args.category, args.amount);
    std::cout << "Added expense with ID: " << id << std::endl;
}

void Cli::handleUpdate(const CliArgs& args) {
    if (args.id <= 0) {
        throw std::invalid_argument("--id is required and must be positive");
    }
    
    bool success = manager.update(args.id, args.date, args.description, 
                                 args.category, args.amount);
    if (success) {
        std::cout << "Updated expense with ID: " << args.id << std::endl;
    } else {
        throw std::invalid_argument("Expense with ID " + std::to_string(args.id) + " not found");
    }
}

void Cli::handleDelete(const CliArgs& args) {
    if (args.id <= 0) {
        throw std::invalid_argument("--id is required and must be positive");
    }
    
    bool success = manager.remove(args.id);
    if (success) {
        std::cout << "Deleted expense with ID: " << args.id << std::endl;
    } else {
        throw std::invalid_argument("Expense with ID " + std::to_string(args.id) + " not found");
    }
}

void Cli::handleList(const CliArgs& args) {
    FilterOptions filter;
    filter.month = args.month;
    filter.year = args.year;
    filter.category = args.category;
    
    SortOptions sort;
    if (args.sortField == "amount") {
        sort.field = SortField::AMOUNT;
    } else if (args.sortField == "date") {
        sort.field = SortField::DATE;
    }
    sort.order = args.sortDesc ? SortOrder::DESC : SortOrder::ASC;
    
    auto expenses = manager.list(filter, sort);
    printExpenseList(expenses);
}

void Cli::handleSummary(const CliArgs& args) {
    FilterOptions filter;
    filter.month = args.month;
    filter.year = args.year;
    
    double total = manager.total(filter);
    printSummary(total, filter);
}

void Cli::handleExport(const CliArgs& args) {
    if (args.outPath.empty()) {
        throw std::invalid_argument("--out is required for export");
    }
    
    FilterOptions filter;
    filter.month = args.month;
    filter.year = args.year;
    filter.category = args.category;
    
    manager.exportCsv(args.outPath, filter);
    std::cout << "Exported to: " << args.outPath << std::endl;
}

void Cli::printExpenseList(const std::vector<Expense>& expenses) const {
    if (expenses.empty()) {
        std::cout << "No expenses found." << std::endl;
        return;
    }
    
    // Calculate column widths
    size_t idWidth = 2;
    size_t dateWidth = 10;
    size_t descWidth = 25;
    size_t catWidth = 15;
    size_t amountWidth = 8;
    
    for (const auto& expense : expenses) {
        descWidth = std::max(descWidth, expense.getDescription().length());
        catWidth = std::max(catWidth, expense.getCategory().length());
    }
    
    // Print header
    std::cout << Format::padRight("ID", idWidth) << "  "
              << Format::padRight("Date", dateWidth) << "  "
              << Format::padRight("Description", descWidth) << "  "
              << Format::padRight("Category", catWidth) << "  "
              << Format::padRight("Amount", amountWidth) << std::endl;
    
    // Print separator
    std::vector<size_t> widths = {idWidth, dateWidth, descWidth, catWidth, amountWidth};
    std::cout << Format::createSeparator(widths) << std::endl;
    
    // Print expenses
    for (const auto& expense : expenses) {
        std::cout << Format::padRight(std::to_string(expense.getId()), idWidth) << "  "
                  << Format::padRight(expense.getDate(), dateWidth) << "  "
                  << Format::padRight(expense.getDescription(), descWidth) << "  "
                  << Format::padRight(expense.getCategory(), catWidth) << "  "
                  << Format::padRight(Format::formatAmount(expense.getAmount()), amountWidth) << std::endl;
    }
}

void Cli::printSummary(double total, const FilterOptions& filter) const {
    if (filter.month > 0 && filter.year > 0) {
        std::cout << "Total expenses for " << filter.year << "-" 
                  << (filter.month < 10 ? "0" : "") << filter.month << ": "
                  << Format::formatAmount(total) << std::endl;
    } else if (filter.month > 0) {
        std::cout << "Total expenses for month " << filter.month << ": "
                  << Format::formatAmount(total) << std::endl;
    } else if (filter.year > 0) {
        std::cout << "Total expenses for year " << filter.year << ": "
                  << Format::formatAmount(total) << std::endl;
    } else {
        std::cout << "Total expenses: " << Format::formatAmount(total) << std::endl;
    }
}

void Cli::printUsage() const {
    std::cout << "Usage: expense-tracker <command> [options]" << std::endl;
    std::cout << "Use --help for detailed help" << std::endl;
}

void Cli::printHelp() const {
    std::cout << "Expense Tracker - Command Line Interface" << std::endl << std::endl;
    
    std::cout << "Commands:" << std::endl;
    std::cout << "  add       Add a new expense" << std::endl;
    std::cout << "  update    Update an existing expense" << std::endl;
    std::cout << "  delete    Delete an expense" << std::endl;
    std::cout << "  list      List expenses with optional filtering" << std::endl;
    std::cout << "  summary   Show expense totals" << std::endl;
    std::cout << "  export    Export expenses to CSV" << std::endl;
    std::cout << "  --help    Show this help message" << std::endl << std::endl;
    
    std::cout << "Examples:" << std::endl;
    std::cout << "  expense-tracker add --description \"Lunch\" --amount 20" << std::endl;
    std::cout << "  expense-tracker list --month 8 --year 2025" << std::endl;
    std::cout << "  expense-tracker summary --month 8" << std::endl;
    std::cout << "  expense-tracker export csv --out expenses.csv" << std::endl;
} 