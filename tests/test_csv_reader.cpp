#include <gtest/gtest.h>

#include "pricelab/csv_reader.hpp"

#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

std::vector<double> parseCsv(const std::string& text) {
    std::istringstream input(text);
    return pricelab::readPricesCsv(input);
}

TEST(CsvReaderTest, ReadsValidPrices) {
    EXPECT_EQ(parseCsv("date,close\n2026-01-12,100\n2026-01-13,120.5\n"
                       "2026-01-14,90"),
              (std::vector<double>{100.0, 120.5, 90.0}));
}

TEST(CsvReaderTest, SupportsCrLfAndUtf8Bom) {
    EXPECT_EQ(parseCsv("\xEF\xBB\xBF" "date,close\r\n2024-02-28,100\r\n"
                       "2024-02-29,110\r\n2024-03-01,99\r\n"),
              (std::vector<double>{100.0, 110.0, 99.0}));
}

TEST(CsvReaderTest, RejectsInvalidHeader) {
    for (const std::string text : {"", "close,date\n", "date;close\n"}) {
        EXPECT_THROW(parseCsv(text), std::runtime_error);
    }
}

TEST(CsvReaderTest, RejectsMalformedRows) {
    for (const std::string row : {"2026-01-13", "2026-01-13,100,200",
                                  "2026-01-13,", ",100", ""}) {
        EXPECT_THROW(parseCsv("date,close\n2026-01-12,100\n" + row +
                              "\n2026-01-14,90\n"),
                     std::runtime_error);
    }
}

TEST(CsvReaderTest, RejectsInvalidCalendarDates) {
    for (const std::string date : {"2026-02-29", "1900-02-29", "2026-04-31",
                                   "2026-13-01", "2026-00-01", "2026-01-00",
                                   "2026-1-12", "0000-01-01", "202x-01-01"}) {
        EXPECT_THROW(parseCsv("date,close\n" + date +
                              ",100\n2027-01-02,110\n2027-01-03,90\n"),
                     std::runtime_error);
    }
}

TEST(CsvReaderTest, RejectsDuplicateAndOutOfOrderDates) {
    for (const std::string date : {"2026-01-12", "2026-01-11"}) {
        EXPECT_THROW(parseCsv("date,close\n2026-01-12,100\n" + date +
                              ",110\n2026-01-14,90\n"),
                     std::runtime_error);
    }
}

TEST(CsvReaderTest, RejectsInvalidPrices) {
    for (const std::string price : {"0", "-1", "nan", "inf", "100abc",
                                    "10.5.2", " 100", "100 ", "1e3"}) {
        EXPECT_THROW(parseCsv("date,close\n2026-01-12,100\n2026-01-13," +
                              price + "\n2026-01-14,90\n"),
                     std::runtime_error);
    }
    EXPECT_THROW(parseCsv("date,close\n2026-01-12,100\n2026-01-13," +
                          std::string(400, '9') + "\n2026-01-14,90\n"),
                 std::runtime_error);
}

TEST(CsvReaderTest, RejectsInsufficientData) {
    EXPECT_THROW(parseCsv("date,close\n"), std::runtime_error);
    EXPECT_THROW(parseCsv("date,close\n2026-01-12,100\n2026-01-13,110\n"),
                 std::runtime_error);
}

TEST(CsvReaderTest, ReportsInvalidRowNumber) {
    try {
        parseCsv("date,close\n2026-01-12,100\n2026-01-13,wrong\n");
        FAIL() << "Expected CSV validation error";
    } catch (const std::runtime_error& error) {
        EXPECT_NE(std::string(error.what()).find("CSV line 3"), std::string::npos);
    }
}

TEST(CsvReaderTest, RejectsFailedStream) {
    std::istringstream input("date,close\n2026-01-12,100\n");
    input.setstate(std::ios::badbit);
    EXPECT_THROW(pricelab::readPricesCsv(input), std::runtime_error);
}

} // namespace
