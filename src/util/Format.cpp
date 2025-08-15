#include "Format.hpp"
#include <iomanip>
#include <sstream>

std::string Format::formatAmount(double amount) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2) << amount;
    return oss.str();
}

std::string Format::padRight(const std::string& str, size_t width) {
    if (str.length() >= width) {
        return str;
    }
    return str + std::string(width - str.length(), ' ');
}

std::string Format::padLeft(const std::string& str, size_t width) {
    if (str.length() >= width) {
        return str;
    }
    return std::string(width - str.length(), ' ') + str;
}

std::string Format::createSeparator(const std::vector<size_t>& widths) {
    std::string separator;
    for (size_t width : widths) {
        separator += std::string(width, '-') + "  ";
    }
    return separator;
}

std::string Format::escapeCsvField(const std::string& field) {
    if (field.find(',') != std::string::npos || field.find('"') != std::string::npos) {
        std::string escaped = "\"";
        for (char c : field) {
            if (c == '"') {
                escaped += "\"\"";
            } else {
                escaped += c;
            }
        }
        escaped += "\"";
        return escaped;
    }
    return field;
} 