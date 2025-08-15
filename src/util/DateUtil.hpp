#pragma once

#include <string>

class DateUtil {
public:
    // Get today's date in YYYY-MM-DD format
    static std::string today();
    
    // Validate date format YYYY-MM-DD
    static bool isValidYMD(const std::string& date);
    
    // Extract year from YYYY-MM-DD date string
    static int yearOf(const std::string& date);
    
    // Extract month from YYYY-MM-DD date string
    static int monthOf(const std::string& date);
}; 