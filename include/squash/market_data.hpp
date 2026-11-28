#pragma once

#include <vector>
#include <cstdint>

namespace squash {

    struct marketData {
        std::vector<int64_t> timestampt;
        std::vector<int64_t> prices;
        std::vector<int64_t> volumes;
    };

}