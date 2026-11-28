#include <iostream>
#include <cstdint>
#include <vector>
#include "squash/encoding.hpp"
#include "squash/varint.hpp"

int main() {
    std::vector<int64_t> prices = {
    15021, 15022, 15024,
    15023, 15023, 15025
    };

    std::vector<int64_t> deltas = squash::deltaEncode(prices);

    std::cout << "Compression: " << "\n";
    for (int64_t delta: deltas) {
        uint64_t zigzag = squash::zigzagEncode(delta);
        std::cout << "Delta: " << delta << " -> ZigZag: " << zigzag << "\n";
    }

    return 0;
}