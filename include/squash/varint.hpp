#pragma once

#include <cstdint>
#include <vector>
#include <cstddef>

namespace squash {
    void varintEncode(
        uint64_t value,
        std::vector<uint8_t>& output
    );

    uint64_t varintDecode(
        const std::vector<uint8_t>& input,
        std::size_t& offset
    );
}