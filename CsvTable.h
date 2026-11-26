#pragma once
#include <map>
#include <string>
#include <vector>
using namespace std;

class CsvTable
{
public:
    explicit CsvTable(const string& file);
    const vector<double>& column(const string& name) const;
    int rows() const;
    string header() const;

private:
    string file_;
    string header_;
    int rows_ = 0;
    vector<string> names_;
    map<string, vector<double>> cols_;
};
