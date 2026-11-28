#pragma once

#include <vector>
#include <cstdint>

namespace squash {
    std::vector<uint8_t> compressColumn(
        const std::vector<int64_t>& data
    );

    std::vector<int64_t> decompressColumn(
        const std::vector<uint8_t>& data
    );
}