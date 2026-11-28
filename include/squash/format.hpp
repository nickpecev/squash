#pragma once

#include <string>
#include <cstdint>
#include <iosfwd>
#include "squash/market_data.hpp"

namespace squash {

    void writeUint64(std::ostream& stream, uint64_t value);

    uint64_t readUint64(std::istream& stream);

    void compressFile(
        const MarketData& data,
        const std::string& path
    );

    MarketData decompressFile(const std::string& path);

}