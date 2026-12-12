#include "pricelab/analysis.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace pricelab {
namespace {

void validatePrice(double price) {
    if (!std::isfinite(price) || price <= 0.0) {
        throw std::invalid_argument("Prices must be finite and positive");
    }
}

void validatePrices(const std::vector<double>& prices, std::size_t minimum) {
    if (prices.size() < minimum) {
        throw std::invalid_argument("Not enough prices");
    }
    for (double price : prices) {
        validatePrice(price);
    }
}

double checkedResult(double value) {
    if (!std::isfinite(value)) {
        throw std::overflow_error("Non-finite calculation result");
    }
    return value;
}

double priceReturn(double first, double last) {
    return checkedResult((last - first) / first * 100.0);
}

std::vector<double> periodicReturns(const std::vector<double>& prices) {
    std::vector<double> returns;
    returns.reserve(prices.size() - 1);
    for (std::size_t i = 1; i < prices.size(); ++i) {
        returns.push_back(priceReturn(prices[i - 1], prices[i]));
    }
    return returns;
}

double sampleVolatility(const std::vector<double>& returns) {
    double scale = 0.0;
    for (double value : returns) {
        scale = std::max(scale, std::abs(value));
    }
    if (scale == 0.0) {
        return 0.0;
    }

    // Масштабирование предотвращает переполнение при возведении в квадрат.
    double mean = 0.0;
    double m2 = 0.0;
    std::size_t count = 0;
    for (double value : returns) {
        const double normalized = value / scale;
        ++count;
        const double delta = normalized - mean;
        mean += delta / static_cast<double>(count);
        m2 += delta * (normalized - mean);
    }
    const double variance = m2 / static_cast<double>(count - 1);
    return checkedResult(scale * std::sqrt(std::max(0.0, variance)));
}

double maxDrawdown(const std::vector<double>& prices) {
    double peak = prices.front();
    double maximum = 0.0;
    for (double price : prices) {
        peak = std::max(peak, price);
        maximum = std::max(maximum, (peak - price) / peak * 100.0);
    }
    return maximum;
}

} // namespace

double calculateTotalReturn(double firstPrice, double lastPrice) {
    validatePrice(firstPrice);
    validatePrice(lastPrice);
    return priceReturn(firstPrice, lastPrice);
}

std::vector<double> calculatePeriodicReturns(const std::vector<double>& prices) {
    validatePrices(prices, 2);
    return periodicReturns(prices);
}

double calculateVolatility(const std::vector<double>& prices) {
    validatePrices(prices, 3);
    return sampleVolatility(periodicReturns(prices));
}

double calculateMaxDrawdown(const std::vector<double>& prices) {
    validatePrices(prices, 1);
    return maxDrawdown(prices);
}

AnalysisResult analyzePrices(const std::vector<double>& prices) {
    validatePrices(prices, 3);
    AnalysisResult result{};
    result.totalReturn = priceReturn(prices.front(), prices.back());
    result.periodicReturns = periodicReturns(prices);
    result.volatility = sampleVolatility(result.periodicReturns);
    result.maxDrawdown = maxDrawdown(prices);
    return result;
}

} // namespace pricelab
