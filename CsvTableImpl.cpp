#include "CsvTable.h"
#include <fstream>
#include <stdexcept>

namespace {
std::vector<std::string> split(const std::string& s, char sep) {
    std::vector<std::string> out;
    size_t start = 0, pos = s.find(sep);
    while (pos != std::string::npos) {
        out.push_back(s.substr(start, pos - start));
        start = pos + 1;
        pos = s.find(sep, start);
    }
    out.push_back(s.substr(start));
    return out;
}
} // namespace

CsvTable::CsvTable(const std::string& file) {
    file_ = file;
    std::ifstream in(file_);
    if (!in) {
        throw std::runtime_error("Cannot open file: " + file_);
    }
    std::string line;
    if (!std::getline(in, line)) {
        throw std::runtime_error("Empty file (missing header): " + file_);
    }
    if (!line.empty() && line.back() == '\r') line.pop_back();
    header_ = line;
    names_ = split(header_, ',');

    size_t line_no = 1;
    while (std::getline(in, line)) {
        ++line_no;
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;

        std::vector<std::string> f = split(line, ',');
        if (f.size() != names_.size()) {
            throw std::runtime_error("Line " + std::to_string(line_no)
                + ": column count mismatch (expected " + std::to_string(names_.size())
                + ", got " + std::to_string(f.size()) + ")");
        }
        for (size_t i = 0; i < names_.size(); i++) {
            double val = 0.0;
            try {
                size_t pos = 0;
                val = std::stod(f[i], &pos);
                if (pos != f[i].size()) {
                    throw std::invalid_argument("trailing characters");
                }
            } catch (const std::exception&) {
                throw std::invalid_argument("Line " + std::to_string(line_no)
                    + ", column '" + names_[i] + "': invalid number '" + f[i] + "'");
            }
            cols_[names_[i]].push_back(val);
        }
        ++rows_;
    }
    if (rows_ == 0) {
        throw std::runtime_error("No data rows in file: " + file_);
    }
}

const std::vector<double>& CsvTable::column(const std::string& name) const {
    auto it = cols_.find(name);
    if (it == cols_.end()) {
        throw std::runtime_error("Missing required column: '" + name + "'");
    }
    return it->second;
}

std::optional<size_t> CsvTable::column_index(const std::string& name) const {
    for (size_t i = 0; i < names_.size(); ++i) {
        if (names_[i] == name) {
            return i;
        }
    }
    return std::nullopt;
}

int CsvTable::rows() const { return rows_; }

std::string CsvTable::header() const { return header_; }
