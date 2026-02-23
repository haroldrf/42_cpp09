#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <sstream>
#include <iomanip>
#include <ctime>
#include <cstdio> // for snprintf

int main() {
    constexpr int N = 1'000'000;
    std::vector<std::string> dates;
    dates.reserve(N);

    // Generate varying dates (2025-09-01 ... 2025-09-30 repeated)
    for (int i = 0; i < N; ++i) {
        int day = (i % 30) + 1;
        char buf[11];
        std::snprintf(buf, sizeof(buf), "2025-09-%02d", day);
        dates.push_back(buf);
    }

    // -------------------------------
    // Method 1: std::get_time (slowest, most flexible)
    // -------------------------------
    {
        auto start = std::chrono::high_resolution_clock::now();

        long long checksum = 0;
        for (const auto& line : dates) {
            std::tm tm = {};
            std::istringstream ss(line);
            ss >> std::get_time(&tm, "%Y-%m-%d");
            if (!ss.fail()) {
                checksum += tm.tm_year + tm.tm_mon + tm.tm_mday;
            }
        }
        checksum += 1900 * N;

        auto end = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> diff = end - start;
        std::cout << "get_time parsing took " << diff.count() << " s, checksum=" << checksum << "\n";
    }

    // -------------------------------
    // Method 2: substr + stoi
    // -------------------------------
    {
        auto start = std::chrono::high_resolution_clock::now();

        long long checksum = 0;
        for (const auto& line : dates) {
            int year  = std::stoi(line.substr(0, 4));
            int month = std::stoi(line.substr(5, 2));
            int day   = std::stoi(line.substr(8, 2));
            checksum += year + month + day;
        }

        auto end = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> diff = end - start;
        std::cout << "substr+stoi parsing took " << diff.count() << " s, checksum=" << checksum << "\n";
    }

    // -------------------------------
    // Method 3: Manual digit math (fastest)
    // -------------------------------
    {
        auto start = std::chrono::high_resolution_clock::now();

        long long checksum = 0;
        for (const auto& line : dates) {
            int year  = (line[0] - '0') * 1000 + (line[1] - '0') * 100
                      + (line[2] - '0') * 10   + (line[3] - '0');
            int month = (line[5] - '0') * 10   + (line[6] - '0');
            int day   = (line[8] - '0') * 10   + (line[9] - '0');
            checksum += year + month + day;
        }

        auto end = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> diff = end - start;
        std::cout << "manual digit parsing took " << diff.count() << " s, checksum=" << checksum << "\n";
    }

    return 0;
}
