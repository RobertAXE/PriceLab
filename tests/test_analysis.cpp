#include <gtest/gtest.h>

#include "pricelab/analysis.hpp"

#include <limits>
#include <stdexcept>
#include <vector>

namespace {

constexpr double tolerance = 1e-10;

TEST(TotalReturnTest, PositiveReturn) {
    EXPECT_DOUBLE_EQ(pricelab::calculateTotalReturn(100.0, 120.0), 20.0);
}

TEST(TotalReturnTest, NegativeAndZeroReturn) {
    EXPECT_DOUBLE_EQ(pricelab::calculateTotalReturn(100.0, 80.0), -20.0);
    EXPECT_DOUBLE_EQ(pricelab::calculateTotalReturn(100.0, 100.0), 0.0);
}

TEST(TotalReturnTest, RejectsInvalidPrices) {
    for (double price : {0.0, -1.0, std::numeric_limits<double>::quiet_NaN(),
                         std::numeric_limits<double>::infinity()}) {
        EXPECT_THROW(pricelab::calculateTotalReturn(price, 100.0), std::invalid_argument);
        EXPECT_THROW(pricelab::calculateTotalReturn(100.0, price), std::invalid_argument);
    }
}

TEST(TotalReturnTest, RejectsOverflow) {
    EXPECT_THROW(pricelab::calculateTotalReturn(
                     std::numeric_limits<double>::min(),
                     std::numeric_limits<double>::max()),
                 std::overflow_error);
}

TEST(PeriodicReturnsTest, PositiveAndNegativeReturns) {
    const auto returns = pricelab::calculatePeriodicReturns({100.0, 110.0, 99.0});
    ASSERT_EQ(returns.size(), 2u);
    EXPECT_NEAR(returns[0], 10.0, tolerance);
    EXPECT_NEAR(returns[1], -10.0, tolerance);
}

TEST(PeriodicReturnsTest, RejectsShortSeries) {
    EXPECT_THROW(pricelab::calculatePeriodicReturns({}), std::invalid_argument);
    EXPECT_THROW(pricelab::calculatePeriodicReturns({100.0}), std::invalid_argument);
}

TEST(VolatilityTest, SampleStandardDeviation) {
    EXPECT_NEAR(pricelab::calculateVolatility({100.0, 110.0, 99.0}),
                14.14213562373095, tolerance);
}

TEST(VolatilityTest, ConstantPricesAndReturns) {
    EXPECT_DOUBLE_EQ(pricelab::calculateVolatility({100.0, 100.0, 100.0}), 0.0);
    EXPECT_DOUBLE_EQ(pricelab::calculateVolatility({100.0, 200.0, 400.0}), 0.0);
}

TEST(VolatilityTest, RejectsShortSeries) {
    EXPECT_THROW(pricelab::calculateVolatility({100.0, 110.0}), std::invalid_argument);
}

TEST(MaxDrawdownTest, UsesRunningPeak) {
    EXPECT_NEAR(pricelab::calculateMaxDrawdown({100.0, 120.0, 90.0, 110.0}),
                25.0, tolerance);
    EXPECT_NEAR(pricelab::calculateMaxDrawdown({100.0, 80.0, 200.0, 100.0}),
                50.0, tolerance);
}

TEST(MaxDrawdownTest, IncreasingAndSinglePriceSeries) {
    EXPECT_DOUBLE_EQ(pricelab::calculateMaxDrawdown({100.0, 110.0, 120.0}), 0.0);
    EXPECT_DOUBLE_EQ(pricelab::calculateMaxDrawdown({100.0}), 0.0);
    EXPECT_THROW(pricelab::calculateMaxDrawdown({}), std::invalid_argument);
}

TEST(AnalysisTest, CompleteReport) {
    const auto result = pricelab::analyzePrices({100.0, 110.0, 99.0});
    EXPECT_NEAR(result.totalReturn, -1.0, tolerance);
    ASSERT_EQ(result.periodicReturns.size(), 2u);
    EXPECT_NEAR(result.periodicReturns[0], 10.0, tolerance);
    EXPECT_NEAR(result.periodicReturns[1], -10.0, tolerance);
    EXPECT_NEAR(result.volatility, 14.14213562373095, tolerance);
    EXPECT_NEAR(result.maxDrawdown, 10.0, tolerance);
}

TEST(AnalysisTest, RejectsInvalidIntermediatePrices) {
    for (double price : {0.0, -1.0, std::numeric_limits<double>::quiet_NaN(),
                         std::numeric_limits<double>::infinity()}) {
        const std::vector<double> prices{100.0, price, 110.0};
        EXPECT_THROW(pricelab::calculatePeriodicReturns(prices), std::invalid_argument);
        EXPECT_THROW(pricelab::calculateVolatility(prices), std::invalid_argument);
        EXPECT_THROW(pricelab::calculateMaxDrawdown(prices), std::invalid_argument);
        EXPECT_THROW(pricelab::analyzePrices(prices), std::invalid_argument);
    }
    EXPECT_THROW(pricelab::analyzePrices({100.0, 110.0}), std::invalid_argument);
}

TEST(AnalysisTest, RejectsOverflowInIntermediateReturns) {
    const std::vector<double> prices{1.0, std::numeric_limits<double>::min(), 1.0};
    EXPECT_THROW(pricelab::analyzePrices(prices), std::overflow_error);
}

} // namespace
