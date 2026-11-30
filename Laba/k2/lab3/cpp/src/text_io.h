#pragma once
#include <iosfwd>
#include <string>
#include <vector>

// Текстовая сериализация: один элемент на строку.
namespace textio {
void validateValue(const std::string& value);  // запрещает перевод строки
void saveLines(const std::string& filename, const std::vector<std::string>& lines);
std::vector<std::string> readLines(std::istream& in);
}  // namespace textio
