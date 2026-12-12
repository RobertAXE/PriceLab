#include "pricelab/csv_reader.hpp"

#include <cmath>
#include <fstream>
#include <locale>
#include <sstream>
#include <stdexcept>
#include <string>

namespace pricelab {
namespace {

void removeCarriageReturn(std::string& line) {
    if (!line.empty() && line.back() == '\r') {
        line.pop_back();
    }
}

bool isDigit(char ch) {
    return ch >= '0' && ch <= '9';
}

bool isLeapYear(int year) {
    return year % 4 == 0 && (year % 100 != 0 || year % 400 == 0);
}

bool isValidDate(const std::string& date) {
    if (date.size() != 10 || date[4] != '-' || date[7] != '-') {
        return false;
    }

    for (std::size_t i = 0; i < date.size(); ++i) {
        if (i != 4 && i != 7 && !isDigit(date[i])) {
            return false;
        }
    }

    const int year = std::stoi(date.substr(0, 4));
    const int month = std::stoi(date.substr(5, 2));
    const int day = std::stoi(date.substr(8, 2));

    if (year == 0 || month < 1 || month > 12 || day < 1) {
        return false;
    }

    constexpr int daysInMonth[] = {31, 28, 31, 30, 31, 30,
                                   31, 31, 30, 31, 30, 31};
    const int maxDay = daysInMonth[month - 1] +
                       (month == 2 && isLeapYear(year) ? 1 : 0);
    return day <= maxDay;
}

bool parsePrice(const std::string& text, double& price) {
    // Ограниченный CSV-диалект: цифры и необязательная десятичная точка.
    if (text.empty() || !isDigit(text.front()) || !isDigit(text.back())) {
        return false;
    }

    bool hasPoint = false;
    for (char ch : text) {
        if (ch == '.' && !hasPoint) {
            hasPoint = true;
        } else if (!isDigit(ch)) {
            return false;
        }
    }

    std::istringstream parser(text);
    parser.imbue(std::locale::classic());
    parser >> price;
    return parser && parser.eof() && std::isfinite(price) && price > 0.0;
}

[[noreturn]] void rowError(std::size_t lineNumber, const std::string& message) {
    throw std::runtime_error("CSV line " + std::to_string(lineNumber) +
                             ": " + message);
}

} // namespace

std::vector<double> readPricesCsv(std::istream& input) {
    std::string line;
    if (!std::getline(input, line)) {
        throw std::runtime_error("Missing CSV header");
    }

    removeCarriageReturn(line);
    if (line.compare(0, 3, "\xEF\xBB\xBF") == 0) {
        line.erase(0, 3);
    }
    if (line != "date,close") {
        rowError(1, "Expected header date,close");
    }

    std::vector<double> prices;
    std::string previousDate;
    std::size_t lineNumber = 1;

    while (std::getline(input, line)) {
        ++lineNumber;
        removeCarriageReturn(line);

        const auto comma = line.find(',');
        if (comma == std::string::npos ||
            line.find(',', comma + 1) != std::string::npos) {
            rowError(lineNumber, "Expected exactly two fields");
        }

        const std::string date = line.substr(0, comma);
        if (!isValidDate(date)) {
            rowError(lineNumber, "Invalid date");
        }
        if (!previousDate.empty() && date <= previousDate) {
            rowError(lineNumber, "Dates must be strictly increasing");
        }

        double price = 0.0;
        if (!parsePrice(line.substr(comma + 1), price)) {
            rowError(lineNumber, "Price must be a positive finite decimal");
        }

        prices.push_back(price);
        previousDate = date;
    }

    if (input.bad() || !input.eof()) {
        throw std::runtime_error("CSV read error");
    }
    if (prices.size() < 3) {
        throw std::runtime_error("At least three prices are required");
    }

    return prices;
}

std::vector<double> loadPricesCsv(const std::filesystem::path& path) {
    std::ifstream input(path);
    if (!input) {
        throw std::runtime_error("Cannot open CSV file: " + path.string());
    }
    return readPricesCsv(input);
}

} // namespace pricelab
