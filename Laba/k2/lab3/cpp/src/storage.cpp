#include "storage.h"

#include <array>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <limits>
#include <stdexcept>
#include <string_view>
#include <utility>

#include "text_io.h"

namespace storage {
namespace {

constexpr std::array<char, 4> kSignature = {'L', 'R', '3', 'B'};
constexpr std::string_view kKinds = "AFLKQHVTSOP";

template <typename Size>
void writeSize(std::ostream& out, Size size) {
    std::array<char, sizeof(Size)> bytes{};
    for (auto& byte : bytes) {
        byte = static_cast<char>(size & 0xff);
        size >>= 8;
    }
    out.write(bytes.data(), bytes.size());
}

template <typename Size>
Size readSize(std::istream& in, std::streamoff& remaining) {
    std::array<char, sizeof(Size)> bytes{};
    if (!in.read(bytes.data(), bytes.size())) {
        throw std::runtime_error("truncated Lab 3 file");
    }
    remaining -= static_cast<std::streamoff>(bytes.size());
    Size size = 0;
    for (auto it = bytes.rbegin(); it != bytes.rend(); ++it) {
        size = (size << 8) | static_cast<unsigned char>(*it);
    }
    return size;
}

File readBinary(std::istream& in, std::streamoff remaining) {
    const auto kind = static_cast<char>(in.get());
    if (kKinds.find(kind) == std::string_view::npos) {
        throw std::runtime_error("unknown or missing Lab 3 file type");
    }
    --remaining;
    const auto count = readSize<std::uint64_t>(in, remaining);
    const auto lengthPrefixSize = static_cast<std::streamoff>(sizeof(std::uint32_t));
    if (remaining < 0 || count > static_cast<std::uint64_t>(remaining / lengthPrefixSize)) {
        throw std::runtime_error("invalid Lab 3 record count");
    }
    std::vector<std::string> records;
    for (std::uint64_t i = 0; i < count; ++i) {
        const auto size = readSize<std::uint32_t>(in, remaining);
        if (size > remaining) {
            throw std::runtime_error("invalid Lab 3 record length");
        }
        std::string record(size, '\0');
        if (!in.read(record.data(), size)) {
            throw std::runtime_error("truncated Lab 3 record");
        }
        remaining -= size;
        records.push_back(std::move(record));
    }
    if (remaining != 0 || in.peek() != std::char_traits<char>::eof() || in.bad()) {
        throw std::runtime_error("unexpected data after Lab 3 records");
    }
    return {kind, std::move(records)};
}

}  // namespace

void save(const std::string& filename, const std::vector<std::string>& records, char kind) {
    if (std::filesystem::path(filename).extension() == ".txt") {
        textio::saveLines(filename, records);
    } else {
        saveBinary(filename, records, kind);
    }
}

void saveBinary(const std::string& filename, const std::vector<std::string>& records, char kind) {
    if (kKinds.find(kind) == std::string_view::npos) {
        throw std::invalid_argument("unknown Lab 3 file type");
    }
    for (const auto& record : records) {
        if (record.size() > std::numeric_limits<std::uint32_t>::max()) {
            throw std::length_error("record is too long for a Lab 3 file");
        }
    }
    std::ofstream out(filename, std::ios::binary);
    if (!out) {
        throw std::runtime_error("cannot open for writing: " + filename);
    }
    out.write(kSignature.data(), kSignature.size());
    out.put(kind);
    writeSize(out, static_cast<std::uint64_t>(records.size()));
    for (const auto& record : records) {
        writeSize(out, static_cast<std::uint32_t>(record.size()));
        out.write(record.data(), static_cast<std::streamsize>(record.size()));
    }
    out.close();
    if (!out) {
        throw std::runtime_error("write failed: " + filename);
    }
}

File read(const std::string& filename) {
    std::ifstream in(filename, std::ios::binary | std::ios::ate);
    const auto size = in.tellg();
    if (size < 0 || !in.seekg(0)) {
        throw std::runtime_error("cannot open for reading: " + filename);
    }
    std::array<char, kSignature.size()> signature{};
    if (in.read(signature.data(), signature.size()) && signature == kSignature) {
        return readBinary(in, size - static_cast<std::streamoff>(signature.size()));
    }
    in.clear();
    in.seekg(0);
    return {'\0', textio::readLines(in)};
}

std::vector<std::string> load(const std::string& filename, char kind) {
    auto file = read(filename);
    if (file.kind != '\0' && file.kind != kind) {
        throw std::runtime_error("file contains another data structure");
    }
    return std::move(file.records);
}

}  // namespace storage
