#include "CsvTable.h"
#include <cmath>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>

int main(int argc, char* argv[]) {
    try {
        std::string filename = (argc >= 2) ? argv[1] : "data.txt";
        const CsvTable p(filename);

        const std::vector<double>& steps = p.column("step");
        const std::vector<double>& rf2 = p.column("RF2");

        std::map<int, std::vector<double>> groups;
        for (size_t i = 0; i < steps.size(); ++i) {
            int s = static_cast<int>(steps[i]);
            groups[s].push_back(rf2[i]);
        }

        for (const auto& kv : groups) {
            int step_id = kv.first;
            if (step_id < 2) { continue; }
            const std::vector<double>& vals = kv.second;
            double mn = vals[0], mx = vals[0], sum = 0.0;
            double peak_abs = std::abs(vals[0]);
            for (size_t i = 0; i < vals.size(); ++i) {
                if (std::abs(vals[i]) > peak_abs) peak_abs = std::abs(vals[i]);
                if (vals[i] < mn) mn = vals[i];
                if (vals[i] > mx) mx = vals[i];
                sum += vals[i];
            }
            std::cout << "step " << step_id
                      << " count=" << vals.size()
                      << " min=" << mn
                      << " max=" << mx
                      << " mean=" << sum / vals.size()
                      << " peak_abs=" << peak_abs << "\n";
        }
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
}
