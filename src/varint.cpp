#include "squash/varint.hpp"
#include <stdexcept>

namespace squash {

void varintEncode(uint64_t value, std::vector<uint8_t>& output) {
    while (value >= 0x80) {
        output.push_back(static_cast<uint8_t>((value & 0x7F) | 0x80));
        value >>= 7;
    }
    output.push_back(static_cast<uint8_t>(value));
}

uint64_t varintDecode(const std::vector<uint8_t>& input, std::size_t& offset) {
    uint64_t result = 0;
    int shift = 0;

    while (offset < input.size()) {
        uint8_t byte = input[offset++];

        if (shift == 63 && byte > 0x01) {
            throw std::overflow_error("Varint overflow: exceeds 64-bit integer");
        }

        result |= static_cast<uint64_t>(byte & 0x7F) << shift;

        if ((byte & 0x80) == 0) {
            return result;
        }

        shift += 7;
    }

    throw std::runtime_error("Varint decode error: unexpected end");
}

}