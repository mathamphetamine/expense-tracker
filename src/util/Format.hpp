#pragma once

#include <string>
#include <vector>

class Format {
public:
    // Format amount as currency with 2 decimal places
    static std::string formatAmount(double amount);
    
    // Pad string to specified width
    static std::string padRight(const std::string& str, size_t width);
    
    // Pad string to specified width with left alignment
    static std::string padLeft(const std::string& str, size_t width);
    
    // Create a separator line with specified widths
    static std::string createSeparator(const std::vector<size_t>& widths);
    
    // Escape CSV field (wrap in quotes if contains comma)
    static std::string escapeCsvField(const std::string& field);
}; 