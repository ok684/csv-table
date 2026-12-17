#include "CsvTable.h"
#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <string>

static void check(bool cond, const std::string& msg) {
    if (!cond) {
        std::cerr << "TEST FAILED: " << msg << "\n";
        std::exit(1);
    }
}

static void test_normal() {
    const CsvTable t("data.txt");
    check(t.rows() == 12, "data.txt should have 12 rows");
    check(t.column("step").size() == 12, "step column size should be 12");
    check(t.column("RF2").size() == 12, "RF2 column size should be 12");
}

static void test_empty() {
    bool threw = false;
    try {
        const CsvTable t("tests/empty.csv");
        (void)t;
    } catch (const std::runtime_error& e) {
        threw = true;
        std::string msg = e.what();
        check(msg.find("Empty file") != std::string::npos,
              "empty error should mention 'Empty file', got: " + msg);
    }
    check(threw, "empty.csv should throw runtime_error");
}

static void test_bad_row_and_missing_col() {
    bool threw_bad = false;
    try {
        const CsvTable t("tests/bad_row.csv");
        (void)t;
    } catch (const std::invalid_argument& e) {
        threw_bad = true;
        std::string msg = e.what();
        check(msg.find("Line 3") != std::string::npos,
              "bad_row error should mention 'Line 3', got: " + msg);
        check(msg.find("RF2") != std::string::npos,
              "bad_row error should mention 'RF2', got: " + msg);
    }
    check(threw_bad, "bad_row.csv should throw invalid_argument");

    bool threw_missing = false;
    try {
        const CsvTable t("tests/missing_col.csv");
        (void)t.column("RF2");
    } catch (const std::runtime_error& e) {
        threw_missing = true;
        std::string msg = e.what();
        check(msg.find("Missing required column") != std::string::npos,
              "missing_col error should mention 'Missing required column', got: " + msg);
        check(msg.find("RF2") != std::string::npos,
              "missing_col error should mention 'RF2', got: " + msg);
    }
    check(threw_missing, "missing_col.csv should throw runtime_error");
}

static void test_missing_file() {
    bool threw = false;
    try {
        const CsvTable t("tests/no_such_file.csv");
        (void)t;
    } catch (const std::runtime_error& e) {
        threw = true;
        std::string msg = e.what();
        check(msg.find("Cannot open file") != std::string::npos,
              "missing file error should mention 'Cannot open file', got: " + msg);
    }
    check(threw, "missing file should throw runtime_error");
}

static void test_column_index() {
    const CsvTable t("data.txt");

    auto idx_step = t.column_index("step");
    check(idx_step.has_value(), "step column should be found");
    check(*idx_step == 0, "step column index should be 0");

    auto idx_rf2 = t.column_index("RF2");
    check(idx_rf2.has_value(), "RF2 column should be found");
    check(*idx_rf2 == 3, "RF2 column index should be 3");

    auto idx_missing = t.column_index("NoSuch");
    check(!idx_missing.has_value(), "NoSuch column should return nullopt");
    check(idx_missing.value_or(999) == 999, "value_or should return fallback 999");
    check(!idx_missing.has_value(), "value_or should not modify the original optional");
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: test_csv <normal|empty|bad_row|missing_file|column_index>\n";
        return 1;
    }
    std::string mode = argv[1];
    if (mode == "normal") {
        test_normal();
    } else if (mode == "empty") {
        test_empty();
    } else if (mode == "bad_row") {
        test_bad_row_and_missing_col();
    } else if (mode == "missing_file") {
        test_missing_file();
    } else if (mode == "column_index") {
        test_column_index();
    } else {
        std::cerr << "Unknown test mode: " << mode << "\n";
        return 1;
    }
    return 0;
}
