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
    out.close();
    if (!out) {
        throw std::runtime_error("write failed: " + filename);
    }
}

std::vector<std::string> readLines(std::istream& in) {
    std::vector<std::string> lines;
    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        lines.push_back(line);
    }
    if (in.bad() || !in.eof()) {
        throw std::runtime_error("could not read text records");
    }
    return lines;
}

}  // namespace textio
