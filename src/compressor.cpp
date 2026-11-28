#include "squash/compressor.hpp"
#include "squash/encoding.hpp"
#include "squash/varint.hpp"

namespace squash {

std::vector<uint8_t> compressColumn(
    const std::vector<int64_t>& data
) {
    std::vector<int64_t> deltas = deltaEncode(data);
    std::vector<uint8_t> compressed;
    compressed.reserve(deltas.size());

    for (int64_t delta : deltas) {
        uint64_t zigzag = zigzagEncode(delta);
        varintEncode(zigzag, compressed);
    }

    return compressed;
}

std::vector<int64_t> decompressColumn(
    const std::vector<uint8_t>& data
) {
    std::vector<int64_t> deltas;
    std::size_t offset = 0;

    while (offset < data.size()) {
        uint64_t encoded = varintDecode(data, offset);
        int64_t delta = zigzagDecode(encoded);
        deltas.push_back(delta);
    }

    return deltaDecode(deltas);
}

}