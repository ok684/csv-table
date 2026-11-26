//// FileName.cpp —— 第三步：按 step 分组，算 min / max / mean
//
//#include <cstdio>
//#include <fstream>
//#include <iostream>
//#include <map>
//#include <string>
//#include <vector>
//
//int main() {
//    std::ifstream in("data.txt");
//    if (!in) {
//        std::cout << "打不开 data.txt\n";
//        return 1;
//    }
//
//    std::string line;
//    std::getline(in, line);                  // 吃掉表头
//
//    std::map<int, std::vector<double>> u2;    // step -> 这一组的所有 U2
//    std::map<int, std::vector<double>> rf2;   // step -> 这一组的所有 RF2
//
//    while (std::getline(in, line)) {
//        int    step = 0;
//        int    node = 0;
//        double u = 0.0;
//        double rf = 0.0;
//
//        int n = std::sscanf(line.c_str(), "%d,%d,%lf,%lf", &step, &node, &u, &rf);
//        if (n != 4) continue;
//
//        u2[step].push_back(u);      // 按 step 分别存
//        rf2[step].push_back(rf);
//        (void)node;
//    }
//
//    for (const auto& kv : u2) {
//        int step = kv.first;                        // 组号
//        const std::vector<double>& vu = kv.second;  // 这一组的 U2
//        const std::vector<double>& vr = rf2[step];  // 同一组的 RF2
//
//        if (vu.empty() || vr.empty()) continue;     // 空组不能算平均
//
//        double umin = vu[0], umax = vu[0], usum = 0.0;
//        for (double x : vu) {
//            if (x < umin) umin = x;
//            if (x > umax) umax = x;
//            usum += x;
//        }
//
//        double rmin = vr[0], rmax = vr[0], rsum = 0.0;
//        for (double x : vr) {
//            if (x < rmin) rmin = x;
//            if (x > rmax) rmax = x;
//            rsum += x;
//        }
//
//        std::printf("step %d  n=%d  U2 min=%.3f max=%.3f mean=%.4f  RF2 min=%.1f max=%.1f mean=%.1f\n",
//            step, (int)vu.size(),
//            umin, umax, usum / vu.size(),
//            rmin, rmax, rsum / vr.size());
//    }
//
//    return 0;
//}
