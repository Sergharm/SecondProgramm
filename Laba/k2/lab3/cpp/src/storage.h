#pragma once

#include <string>
#include <vector>

namespace storage {
struct File {
    char kind;
    std::vector<std::string> records;
};

// .txt сохраняется в прежнем построчном формате. Остальные файлы — бинарные.
void save(const std::string& filename, const std::vector<std::string>& records, char kind);
void saveBinary(const std::string& filename, const std::vector<std::string>& records, char kind);
File read(const std::string& filename);
std::vector<std::string> load(const std::string& filename, char kind);
}  // namespace storage
