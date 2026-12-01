#include "squash/encoding.hpp"
#include <limits>

namespace squash {

namespace {

int64_t toSigned(uint64_t value) {
    if (value <= static_cast<uint64_t>(std::numeric_limits<int64_t>::max())) {
        return static_cast<int64_t>(value);
    }
    return -static_cast<int64_t>(~value) - 1;
}

}

std::vector<int64_t> deltaEncode(const std::vector<int64_t>& data) {
    std::vector<int64_t> deltas;
    deltas.reserve(data.size());

    uint64_t previous = 0;
    for (int64_t value : data) {
        const uint64_t current = static_cast<uint64_t>(value);
        deltas.push_back(toSigned(current - previous));
        previous = current;
    }
    return deltas;
}

std::vector<int64_t> deltaDecode(const std::vector<int64_t>& data) {
    std::vector<int64_t> decoded;
    decoded.reserve(data.size());

    uint64_t sum = 0;
    for (int64_t delta : data) {
        sum += static_cast<uint64_t>(delta);
        decoded.push_back(toSigned(sum));
    }
    return decoded;
}

uint64_t zigzagEncode(int64_t value) {
    const uint64_t signMask = value < 0 ? ~uint64_t{0} : uint64_t{0};
    return (static_cast<uint64_t>(value) << 1) ^ signMask;
}

int64_t zigzagDecode(uint64_t value) {
    const uint64_t signMask = uint64_t{0} - (value & 1);
    return toSigned((value >> 1) ^ signMask);
}

std::vector<int64_t> deltaOfDeltaEncode(
    const std::vector<int64_t>& data
) {
    if (data.size() < 2) return data;

    std::vector<int64_t> encoded(data.size());

    encoded[0] = data[0];
    encoded[1] = data[1] - data[0];

    for (size_t i = 2; i < data.size(); i++) {
        int64_t previousDelta = data[i - 1] - data[i - 2];
        int64_t currentDelta = data[i] - data[i - 1];

        encoded[i] = currentDelta - previousDelta;
    }

    return encoded;
}

std::vector<int64_t> deltaOfDeltaDecode(
    const std::vector<int64_t>& data
) {
    if (data.size() < 2) return data;

    std::vector<int64_t> decoded(data.size());

    decoded[0] = data[0];
    decoded[1] = data[0] + data[1];

    int64_t previousDelta = data[1];

    for (std::size_t i = 2; i < data.size(); i++) {
        int64_t currentDelta = previousDelta + data[i];
        decoded[i] = decoded[i - 1] + currentDelta;
        
        previousDelta = currentDelta;
    }

    return decoded;
}

}