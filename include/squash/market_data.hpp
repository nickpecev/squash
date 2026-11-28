#pragma once

#include <vector>
#include <cstdint>

namespace squash {

    struct MarketData {
        std::vector<int64_t> timestamps;
        std::vector<int64_t> prices;
        std::vector<int64_t> volumes;
    };

}