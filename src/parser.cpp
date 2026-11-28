#include <stdexcept>
#include <sstream>
#include <fstream>
#include <string>
#include "squash/parser.hpp"

namespace squash {

    MarketData parseCSV(const std::string& path) {
        MarketData data;
        std::ifstream file(path);

        if (!file.is_open()) {
            throw std::runtime_error("Failed to open CSV file");
        }

        std::string line;

        if (!std::getline(file, line)) {
            return data;
        }

        while (std::getline(file, line)) {
            if (line.empty()) continue;

            std::stringstream ss(line);
            std::string cell;
            size_t colIndex = 0;

            while (std::getline(ss, cell, ',')) {
                switch (colIndex) {
                    case 0:
                        data.timestamps.push_back(std::stoll(cell));
                        break;
                    case 1:
                        data.prices.push_back(std::stoll(cell));
                        break;
                    case 2:
                        data.volumes.push_back(std::stoll(cell));
                        break;
                    default:
                        break;
                }
                colIndex++;
            }
        }

        return data;
    }

    void writeCSV(
        const MarketData& data,
        const std::string& path
    ) {
        const std::size_t rows = data.timestamps.size();

        if (data.prices.size() != rows ||
            data.volumes.size() != rows) {
            throw std::runtime_error(
                "Market data columns have unequal lengths"
            );
        }

        std::ofstream file(path);

        if (!file.is_open()) {
            throw std::runtime_error(
                "Failed to open output CSV: " + path
            );
        }

        file << "timestamp,price,volume\n";

        for (std::size_t i = 0; i < rows; ++i) {
            file << data.timestamps[i] << ","
                << data.prices[i] << ","
                << data.volumes[i] << "\n";
        }

        file.close();

        if (!file) {
            throw std::runtime_error(
                "Failed to write CSV file"
            );
        }
    }

}