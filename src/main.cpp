#include "pricelab/analysis.hpp"
#include "pricelab/csv_reader.hpp"

#include <exception>
#include <iomanip>
#include <iostream>
#include <locale>
#include <string>

namespace {

void printUsage(std::ostream& output) {
    output << "Usage: pricelab <csv-file> [--returns]\n"
           << "       pricelab --help\n";
}

} // namespace

int main(int argc, char* argv[]) {
    if (argc == 2 && std::string(argv[1]) == "--help") {
        printUsage(std::cout);
        return 0;
    }

    if (argc < 2 || argc > 3 || argv[1][0] == '\0' ||
        argv[1][0] == '-' ||
        (argc == 3 && std::string(argv[2]) != "--returns")) {
        std::cerr << "Error: Invalid arguments\n";
        printUsage(std::cerr);
        return 2;
    }

    try {
        const auto prices = pricelab::loadPricesCsv(argv[1]);
        const auto result = pricelab::analyzePrices(prices);

        std::cout.imbue(std::locale::classic());
        std::cout << std::fixed << std::setprecision(2)
                  << "PriceLab v0.2\n"
                  << "Observations: " << prices.size() << '\n'
                  << "Total Return: " << result.totalReturn << "%\n"
                  << "Volatility (per period): " << result.volatility << "%\n"
                  << "Maximum Drawdown: " << result.maxDrawdown << "%\n";

        if (argc == 3) {
            std::cout << "Periodic Returns:\n";
            for (std::size_t i = 0; i < result.periodicReturns.size(); ++i) {
                std::cout << "  " << i + 1 << ": "
                          << result.periodicReturns[i] << "%\n";
            }
        }

        return 0;
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}
