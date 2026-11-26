#include "CsvTable.h"
#include <fstream>
#include <stdexcept>

namespace {
vector<string> split(const string& s, char sep) {
    vector<string> out;
    size_t start = 0, pos = s.find(sep);
    while (pos != string::npos) {
        out.push_back(s.substr(start, pos - start));
        start = pos + 1;
        pos = s.find(sep, start);
    }
    out.push_back(s.substr(start));
    return out;
}
} // namespace

CsvTable::CsvTable(const string& file) {
    file_ = file;
    ifstream in(file_);
    if (!in) {
        throw std::runtime_error("Cannot open file: " + file_);
    }
    string line;
    if (!getline(in, line)) {
        throw std::runtime_error("Empty file (missing header): " + file_);
    }
    if (!line.empty() && line.back() == '\r') line.pop_back();
    header_ = line;
    names_ = split(header_, ',');

    size_t line_no = 1;
    while (getline(in, line)) {
        ++line_no;
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;

        vector<string> f = split(line, ',');
        if (f.size() != names_.size()) {
            throw std::runtime_error("Line " + to_string(line_no)
                + ": column count mismatch (expected " + to_string(names_.size())
                + ", got " + to_string(f.size()) + ")");
        }
        for (size_t i = 0; i < names_.size(); i++) {
            double val = 0.0;
            try {
                size_t pos = 0;
                val = stod(f[i], &pos);
                if (pos != f[i].size()) {
                    throw std::invalid_argument("trailing characters");
                }
            } catch (const std::exception&) {
                throw std::invalid_argument("Line " + to_string(line_no)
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

const vector<double>& CsvTable::column(const string& name) const {
    auto it = cols_.find(name);
    if (it == cols_.end()) {
        throw std::runtime_error("Missing required column: '" + name + "'");
    }
    return it->second;
}

int CsvTable::rows() const { return rows_; }

string CsvTable::header() const { return header_; }
