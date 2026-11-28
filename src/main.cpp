#include <iostream>
#include <cstdint>
#include <vector>
#include "squash/compressor.hpp"

int main() {
    std::vector<int64_t> prices = {
    15021, 15022, 15024,
    15023, 15023, 15025
    };

    auto compressed = squash::compressColumn(prices);
    auto restored = squash::decompressColumn(compressed);

    std::cout << "Original size: "
          << prices.size() * sizeof(int64_t)
          << " bytes\n";

    std::cout << "Compressed size: "
            << compressed.size()
            << " bytes\n";

    std::cout << "Round-trip: "
            << (prices == restored ? "PASS" : "FAIL")
            << "\n";

    return 0;
}