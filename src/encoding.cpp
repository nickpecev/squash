#include "squash/encoding.hpp"
#include <numeric>

namespace squash {

std::vector<int64_t> deltaEncode(const std::vector<int64_t>& data) {
    if (data.empty()) return {};

    std::vector<int64_t> deltas(data.size());
    std::adjacent_difference(data.begin(), data.end(), deltas.begin());
    return deltas;
}

std::vector<int64_t> deltaDecode(const std::vector<int64_t>& data) {
    if (data.empty()) return {};

    std::vector<int64_t> decoded(data.size());
    std::partial_sum(data.begin(), data.end(), decoded.begin());
    return decoded;
}

uint64_t zigzagEncode(int64_t value) {
    return (static_cast<uint64_t>(value) << 1) ^ static_cast<uint64_t>(value >> 63);
}

int64_t zigzagDecode(uint64_t value) {
    return static_cast<int64_t>((value >> 1) ^ (~(value & 1) + 1));
}

}