#pragma once

#include <filesystem>
#include <istream>
#include <vector>

namespace pricelab {

/** @brief Читает и проверяет CSV с заголовком date,close.
 *  @param input Поток с ценами в хронологическом порядке.
 *  @return Вектор из трёх или более положительных конечных цен.
 *  @throws std::runtime_error При ошибке чтения или некорректных данных.
 */
std::vector<double> readPricesCsv(std::istream& input);

/** @brief Загружает исторические цены из локального CSV-файла.
 *  @throws std::runtime_error Если файл недоступен или данные некорректны.
 */
std::vector<double> loadPricesCsv(const std::filesystem::path& path);

} // namespace pricelab
