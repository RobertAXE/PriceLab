#pragma once

#include <vector>

namespace pricelab {

/** @brief Общая ценовая доходность в процентах.
 *  @throws std::invalid_argument Если цена не является конечной и положительной.
 *  @throws std::overflow_error Если результат не является конечным.
 */
double calculateTotalReturn(double firstPrice, double lastPrice);

/** @brief Доходности между соседними ценами в процентах.
 *  @param prices Хронологический ряд из двух или более положительных конечных цен.
 *  @throws std::invalid_argument При некорректном ряде.
 *  @throws std::overflow_error При неконечном результате.
 */
std::vector<double> calculatePeriodicReturns(const std::vector<double>& prices);

/** @brief Выборочное стандартное отклонение доходностей в процентах, без годового пересчёта.
 *  @param prices Ряд из трёх или более положительных конечных цен.
 *  @throws std::invalid_argument При некорректном ряде.
 *  @throws std::overflow_error При неконечном результате.
 */
double calculateVolatility(const std::vector<double>& prices);

/** @brief Максимальная просадка в процентах (неотрицательная).
 *  @param prices Ряд из одной или более положительных конечных цен.
 *  @throws std::invalid_argument При некорректном ряде.
 */
double calculateMaxDrawdown(const std::vector<double>& prices);

/** @brief Результат анализа исторического ценового ряда. */
struct AnalysisResult {
    double totalReturn;                   ///< Общая доходность, %.
    std::vector<double> periodicReturns;   ///< Периодические доходности, %.
    double volatility;                    ///< Выборочная волатильность, %.
    double maxDrawdown;                   ///< Максимальная просадка, %.
};

/** @brief Рассчитывает все показатели для ряда из трёх или более цен.
 *  @throws std::invalid_argument При некорректном ряде.
 *  @throws std::overflow_error При неконечном результате.
 */
AnalysisResult analyzePrices(const std::vector<double>& prices);

} // namespace pricelab
