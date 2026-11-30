#pragma once
#include <iosfwd>
#include <string>
#include <vector>

// Консольное меню лабораторной работы. Возвращает код завершения.
namespace app {
int run(std::istream& in, std::ostream& out);
int runCommand(const std::vector<std::string>& args, std::ostream& out, std::ostream& err);
}  // namespace app
