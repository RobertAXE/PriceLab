#include <benchmark/benchmark.h>

#include "pricelab/analysis.hpp"

#include <cstddef>
#include <cstdint>
#include <vector>

namespace {

void BM_TotalReturn(benchmark::State& state) {
    double firstPrice = 100.0;
    double lastPrice = 120.0;
    for (auto _ : state) {
        benchmark::DoNotOptimize(firstPrice);
        benchmark::DoNotOptimize(lastPrice);
        const double result = pricelab::calculateTotalReturn(firstPrice, lastPrice);
        benchmark::DoNotOptimize(result);
    }
}

void BM_AnalyzePrices(benchmark::State& state) {
    const auto count = static_cast<std::size_t>(state.range(0));

    // Детерминированный синтетический ряд создаётся до начала измерения.
    std::vector<double> prices;
    prices.reserve(count);
    for (std::size_t i = 0; i < count; ++i) {
        prices.push_back(100.0 + static_cast<double>(i % 997) * 0.1);
    }

    for (auto _ : state) {
        benchmark::DoNotOptimize(prices.data());
        const auto result = pricelab::analyzePrices(prices);
        benchmark::DoNotOptimize(result.totalReturn);
        benchmark::DoNotOptimize(result.volatility);
        benchmark::DoNotOptimize(result.maxDrawdown);
        benchmark::DoNotOptimize(result.periodicReturns.data());
        benchmark::ClobberMemory();
    }

    state.SetItemsProcessed(state.iterations() * static_cast<std::int64_t>(count));
    state.SetComplexityN(state.range(0));
}

BENCHMARK(BM_TotalReturn);
BENCHMARK(BM_AnalyzePrices)
    ->Arg(100)
    ->Arg(1000)
    ->Arg(10000)
    ->Arg(100000)
    ->Repetitions(5)
    ->ReportAggregatesOnly(true)
    ->UseRealTime()
    ->Unit(benchmark::kMillisecond)
    ->Complexity();

} // namespace

BENCHMARK_MAIN();
