#include "DateUtil.hpp"
#include <chrono>
#include <iomanip>
#include <sstream>
#include <stdexcept>

std::string DateUtil::today() {
    auto now = std::chrono::system_clock::now();
    auto time_t = std::chrono::system_clock::to_time_t(now);
    auto tm = *std::localtime(&time_t);
    
    std::ostringstream oss;
    oss << std::put_time(&tm, "%Y-%m-%d");
    return oss.str();
}

bool DateUtil::isValidYMD(const std::string& date) {
    if (date.length() != 10 || date[4] != '-' || date[7] != '-') {
        return false;
    }
    
    try {
        int year = std::stoi(date.substr(0, 4));
        int month = std::stoi(date.substr(5, 2));
        int day = std::stoi(date.substr(8, 2));
        
        // Basic validation
        if (year < 1900 || year > 2100) return false;
        if (month < 1 || month > 12) return false;
        if (day < 1 || day > 31) return false;
        
        // Simple month/day validation
        if ((month == 4 || month == 6 || month == 9 || month == 11) && day > 30) {
            return false;
        }
        if (month == 2) {
            bool isLeap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
            if (day > (isLeap ? 29 : 28)) return false;
        }
        
        return true;
    } catch (const std::exception&) {
        return false;
    }
}

int DateUtil::yearOf(const std::string& date) {
    if (!isValidYMD(date)) {
        throw std::invalid_argument("Invalid date format");
    }
    return std::stoi(date.substr(0, 4));
}

int DateUtil::monthOf(const std::string& date) {
    if (!isValidYMD(date)) {
        throw std::invalid_argument("Invalid date format");
    }
    return std::stoi(date.substr(5, 2));
} 