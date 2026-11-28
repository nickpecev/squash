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
}