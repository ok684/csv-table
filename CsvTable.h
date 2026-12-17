#pragma once
#include <cstddef>
#include <map>
#include <optional>
#include <string>
#include <vector>

class CsvTable
{
public:
    explicit CsvTable(const std::string& file);
    const std::vector<double>& column(const std::string& name) const;
    std::optional<size_t> column_index(const std::string& name) const;
    int rows() const;
    std::string header() const;

private:
    std::string file_;
    std::string header_;
    int rows_ = 0;
    std::vector<std::string> names_;
    std::map<std::string, std::vector<double>> cols_;
};
