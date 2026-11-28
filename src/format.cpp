#include "squash/format.hpp"
#include "squash/compressor.hpp"

#include <fstream>
#include <vector>
#include <string>
#include <stdexcept>
#include <limits>

namespace squash {

namespace {

constexpr char kMagic[] = "SQSH";
constexpr uint8_t kVersion = 1;

void writeColumn(
    std::ostream& stream,
    const std::vector<int64_t>& column
) {
    const auto bytes = compressColumn(column);

    if (bytes.size() >
        static_cast<uint64_t>(
            std::numeric_limits<std::streamsize>::max()
        )) {
        throw std::runtime_error("Column is too large");
    }

    writeUint64(stream, bytes.size());

    if (!bytes.empty()) {
        stream.write(
            reinterpret_cast<const char*>(bytes.data()),
            static_cast<std::streamsize>(bytes.size())
        );
    }

    if (!stream) {
        throw std::runtime_error("Failed to write column");
    }
}

std::vector<int64_t> readColumn(
    std::istream& stream,
    uint64_t expectedRows
) {
    const uint64_t size = readUint64(stream);

    const auto current = stream.tellg();

    if (current == std::streampos(-1)) {
        throw std::runtime_error("Invalid stream position");
    }

    stream.seekg(0, std::ios::end);
    const auto end = stream.tellg();

    if (end == std::streampos(-1) || end < current) {
        throw std::runtime_error("Invalid file size");
    }

    stream.seekg(current);

    if (!stream) {
        throw std::runtime_error("Failed to seek in file");
    }

    const auto remaining =
        static_cast<uint64_t>(end - current);

    if (size > remaining ||
        size > std::numeric_limits<std::size_t>::max() ||
        size > static_cast<uint64_t>(
            std::numeric_limits<std::streamsize>::max()
        )) {
        throw std::runtime_error("Invalid column size");
    }

    if (expectedRows > size) {
        throw std::runtime_error("Invalid column row count");
    }

    std::vector<uint8_t> bytes(
        static_cast<std::size_t>(size)
    );

    if (!bytes.empty()) {
        stream.read(
            reinterpret_cast<char*>(bytes.data()),
            static_cast<std::streamsize>(size)
        );
    }

    if (!stream) {
        throw std::runtime_error("Truncated column data");
    }

    auto column = decompressColumn(bytes);

    if (column.size() != expectedRows) {
        throw std::runtime_error("Column row count mismatch");
    }

    return column;
}

}


void writeUint64(
    std::ostream& stream,
    uint64_t value
) {
    for (int i = 0; i < 8; ++i) {
        stream.put(
            static_cast<char>(
                (value >> (8 * i)) & 0xFF
            )
        );
    }

    if (!stream) {
        throw std::runtime_error("Failed to write uint64");
    }
}


uint64_t readUint64(std::istream& stream) {
    uint64_t value = 0;

    for (int i = 0; i < 8; ++i) {
        const int byte = stream.get();

        if (byte == std::char_traits<char>::eof()) {
            throw std::runtime_error(
                "Unexpected end of file"
            );
        }

        value |= static_cast<uint64_t>(byte) << (8 * i);
    }

    return value;
}


void compressFile(
    const MarketData& data,
    const std::string& path
) {
    const uint64_t rows = data.timestamps.size();

    if (data.prices.size() != rows ||
        data.volumes.size() != rows) {
        throw std::runtime_error(
            "Market data columns have unequal lengths"
        );
    }

    std::ofstream file(path, std::ios::binary);

    if (!file.is_open()) {
        throw std::runtime_error(
            "Failed to open output file: " + path
        );
    }

    file.write(kMagic, 4);
    file.put(static_cast<char>(kVersion));
    writeUint64(file, rows);

    writeColumn(file, data.timestamps);
    writeColumn(file, data.prices);
    writeColumn(file, data.volumes);

    file.close();

    if (!file) {
        throw std::runtime_error(
            "Failed to write compressed file"
        );
    }
}


MarketData decompressFile(const std::string& path) {
    std::ifstream file(path, std::ios::binary);

    if (!file.is_open()) {
        throw std::runtime_error(
            "Failed to open input file: " + path
        );
    }

    std::string magic(4, '\0');
    file.read(magic.data(), 4);

    if (!file || magic != kMagic) {
        throw std::runtime_error(
            "Invalid Squash file signature"
        );
    }

    const int version = file.get();

    if (version != kVersion) {
        throw std::runtime_error(
            "Unsupported or missing Squash format version"
        );
    }

    const uint64_t rows = readUint64(file);

    MarketData data;

    data.timestamps = readColumn(file, rows);
    data.prices = readColumn(file, rows);
    data.volumes = readColumn(file, rows);

    if (file.peek() != std::char_traits<char>::eof() ||
        file.bad() || !file.eof()) {
        throw std::runtime_error(
            "Unexpected trailing data or read error"
        );
    }

    return data;
}

}