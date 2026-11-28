#pragma once

#include <string>
#include "squash/market_data.hpp"

namespace squash {

    MarketData parseCSV(const std::string& path);
    
    void writeCSV(
        const MarketData& data,
        const std::string& path
    );
}