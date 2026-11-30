#include "text_io.h"

#include <fstream>
#include <stdexcept>

namespace textio {

void validateValue(const std::string& value) {
    if (value.find('\n') != std::string::npos || value.find('\r') != std::string::npos) {
        throw std::invalid_argument("value must not contain line breaks");
    }
}

void saveLines(const std::string& filename, const std::vector<std::string>& lines) {
    std::ofstream out(filename);
    if (!out) {
        throw std::runtime_error("cannot open for writing: " + filename);
    }
    for (const auto& line : lines) {
        out << line << '\n';
    }
    if (!out) {
        throw std::runtime_error("write failed: " + filename);
    }
}

std::vector<std::string> loadLines(const std::string& filename) {
    std::ifstream in(filename);
    if (!in) {
        throw std::runtime_error("cannot open for reading: " + filename);
    }
    std::vector<std::string> lines;
    std::string line;
    while (std::getline(in, line)) {
        lines.push_back(line);
    }
    return lines;
}

}  // namespace textio
