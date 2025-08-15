# Expense Tracker

A simple command-line expense tracker written in C++17 with CSV persistence.

## Features

- Add, update, delete, and list expenses
- Filter by month, year, and category
- Sort by date or amount
- Monthly and yearly summaries
- CSV export functionality
- Clean, aligned output formatting

## Build

### Using Make (Recommended)
```bash
make
make clean  # Clean build artifacts
```

### Using CMake (if available)
```bash
mkdir build && cd build
cmake -DCMAKE_BUILD_TYPE=Release ..
cmake --build .
```

## Usage

### Add an expense
```bash
./expense-tracker add --description "Lunch" --amount 20
./expense-tracker add --description "Dinner" --amount 15.50 --date 2025-08-15 --category Food
```

### Update an expense
```bash
./expense-tracker update --id 1 --amount 25.00 --description "Updated lunch"
```

### Delete an expense
```bash
./expense-tracker delete --id 1
```

### List expenses
```bash
./expense-tracker list
./expense-tracker list --month 8 --year 2025
./expense-tracker list --category Food --sort amount --desc
```

### View summaries
```bash
./expense-tracker summary
./expense-tracker summary --month 8
./expense-tracker summary --month 8 --year 2025
```

### Export to CSV
```bash
./expense-tracker export csv --out expenses.csv
./expense-tracker export csv --out august.csv --month 8 --year 2025
```

## Configuration

Set the database path using the `EXPENSE_TRACKER_DB` environment variable:
```bash
export EXPENSE_TRACKER_DB=/path/to/expenses.csv
```

Default location: `~/.expense_tracker/expenses.csv`

## Future Work

- Budget tracking and alerts
- Category management and validation
- JSON/SQLite storage options
- Interactive mode
- Recurring expenses
- Expense analytics and charts 