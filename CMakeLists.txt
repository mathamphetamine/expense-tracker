cmake_minimum_required(VERSION 3.10)
project(expense-tracker VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Compiler flags
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -pedantic")

# Source files
set(SOURCES
    src/main.cpp
    src/cli/Cli.cpp
    src/domain/Expense.cpp
    src/services/ExpenseManager.cpp
    src/storage/ExpenseStore.cpp
    src/util/DateUtil.cpp
    src/util/Format.cpp
)

# Header files
set(HEADERS
    src/cli/Cli.hpp
    src/domain/Expense.hpp
    src/services/ExpenseManager.hpp
    src/storage/ExpenseStore.hpp
    src/util/DateUtil.hpp
    src/util/Format.hpp
)

# Create executable
add_executable(expense-tracker ${SOURCES} ${HEADERS})

# Include directories
target_include_directories(expense-tracker PRIVATE src)

# Set output directory
set_target_properties(expense-tracker PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
) 