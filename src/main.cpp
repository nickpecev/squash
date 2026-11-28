#include <iostream>
#include <string>
#include <filesystem>
#include <chrono>
#include <iomanip>
#include <stdexcept>

#include "squash/parser.hpp"
#include "squash/format.hpp"

namespace fs = std::filesystem;

namespace {

constexpr const char* kVersion = "0.1.0";

void printHelp() {
    std::cout
        << "Squash v" << kVersion << "\n"
        << "Lossless financial data compression\n\n"

        << "Usage:\n"
        << "  squash compress <input.csv> <output.sq>\n"
        << "  squash decompress <input.sq> <output.csv>\n"
        << "  squash info <input.sq>\n"
        << "  squash help\n";
}


std::string formatBytes(uint64_t bytes) {
    const char* units[] = {
        "B", "KiB", "MiB", "GiB", "TiB"
    };

    double size = static_cast<double>(bytes);
    int unit = 0;

    while (size >= 1024.0 && unit < 4) {
        size /= 1024.0;
        ++unit;
    }

    std::ostringstream result;

    result << std::fixed
           << std::setprecision(2)
           << size << " " << units[unit];

    return result.str();
}


void printStats(
    uint64_t original,
    uint64_t compressed,
    std::size_t rows,
    double elapsed
) {
    const double ratio = compressed > 0
        ? static_cast<double>(original) / compressed
        : 0.0;

    const double reduction = original > 0
        ? 100.0 * (1.0 -
            static_cast<double>(compressed) / original)
        : 0.0;

    std::cout << std::fixed << std::setprecision(2);

    std::cout
        << "\nSquash v" << kVersion << "\n"
        << "-----------------------------------\n"
        << "Records:          " << rows << "\n"
        << "Original size:    " << formatBytes(original) << "\n"
        << "Compressed size:  " << formatBytes(compressed) << "\n"
        << "Compression:      " << ratio << "x\n"
        << "Space saved:      " << reduction << "%\n"
        << "Elapsed:          " << elapsed << " ms\n"
        << "-----------------------------------\n";
}


void validatePaths(
    const std::string& input,
    const std::string& output
) {
    if (!fs::is_regular_file(input)) {
        throw std::runtime_error(
            "Input file does not exist: " + input
        );
    }

    if (fs::exists(output) &&
        fs::equivalent(input, output)) {
        throw std::runtime_error(
            "Input and output cannot be the same file"
        );
    }

    if (fs::exists(output)) {
        throw std::runtime_error(
            "Output file already exists: " + output
        );
    }
}


void handleCompress(
    const std::string& input,
    const std::string& output
) {
    validatePaths(input, output);

    const auto originalSize = fs::file_size(input);

    const auto start = std::chrono::steady_clock::now();

    const auto data = squash::parseCSV(input);
    squash::compressFile(data, output);

    const auto end = std::chrono::steady_clock::now();

    const double elapsed =
        std::chrono::duration<double, std::milli>(
            end - start
        ).count();

    const auto compressedSize = fs::file_size(output);

    printStats(
        originalSize,
        compressedSize,
        data.timestamps.size(),
        elapsed
    );

    std::cout << "Compressed successfully: "
              << output << "\n";
}


void handleDecompress(
    const std::string& input,
    const std::string& output
) {
    validatePaths(input, output);

    const auto start = std::chrono::steady_clock::now();

    const auto data = squash::decompressFile(input);
    squash::writeCSV(data, output);

    const auto end = std::chrono::steady_clock::now();

    const double elapsed =
        std::chrono::duration<double, std::milli>(
            end - start
        ).count();

    printStats(
        fs::file_size(output),
        fs::file_size(input),
        data.timestamps.size(),
        elapsed
    );

    std::cout << "Decompressed successfully: "
              << output << "\n";
}


void handleInfo(const std::string& input) {
    const auto data = squash::decompressFile(input);

    const uint64_t rows = data.timestamps.size();

    const uint64_t rawSize =
        rows * 3 * sizeof(int64_t);

    const uint64_t compressedSize =
        fs::file_size(input);

    std::cout
        << "\nSquash File Information\n"
        << "-----------------------------------\n"
        << "File:             " << input << "\n"
        << "Format version:   1\n"
        << "Records:          " << rows << "\n"
        << "Columns:          3\n"
        << "Raw numeric size: " << formatBytes(rawSize) << "\n"
        << "Compressed size:  " << formatBytes(compressedSize) << "\n";

    if (compressedSize > 0) {
        std::cout
            << "Numeric ratio:    "
            << std::fixed << std::setprecision(2)
            << static_cast<double>(rawSize) / compressedSize
            << "x\n";
    }

    std::cout << "-----------------------------------\n";
}

}


int main(int argc, char* argv[]) {
    try {
        if (argc < 2) {
            printHelp();
            return 0;
        }

        const std::string command = argv[1];

        if (command == "compress") {
            if (argc != 4) {
                throw std::runtime_error(
                    "Usage: squash compress <input> <output>"
                );
            }

            handleCompress(argv[2], argv[3]);
        }

        else if (command == "decompress") {
            if (argc != 4) {
                throw std::runtime_error(
                    "Usage: squash decompress <input> <output>"
                );
            }

            handleDecompress(argv[2], argv[3]);
        }

        else if (command == "info") {
            if (argc != 3) {
                throw std::runtime_error(
                    "Usage: squash info <input>"
                );
            }

            handleInfo(argv[2]);
        }

        else if (
            command == "help" ||
            command == "--help" ||
            command == "-h"
        ) {
            printHelp();
        }

        else if (command == "--version") {
            std::cout << "Squash v" << kVersion << "\n";
        }

        else {
            throw std::runtime_error(
                "Unknown command: " + command
            );
        }

        return 0;
    }

    catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << "\n";
        return 1;
    }
}