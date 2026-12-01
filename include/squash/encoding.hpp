#pragma once

#include <vector>
#include <cstdint>

namespace squash {
    std::vector<int64_t> deltaEncode(
        const std::vector<int64_t>& data
    );

    std::vector<int64_t> deltaDecode(
        const std::vector<int64_t>& data
    );

    uint64_t zigzagEncode(int64_t value);
    int64_t zigzagDecode(uint64_t value);

    std::vector<int64_t> deltaOfDeltaEncode(
        const std::vector<int64_t>& data
    );
    std::vector<int64_t> deltaOfDeltaDecode(
        const std::vector<int64_t>& data
    );
}