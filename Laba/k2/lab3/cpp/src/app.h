#pragma once
#include <iosfwd>

// Консольное меню лабораторной работы. Возвращает код завершения.
namespace app {
int run(std::istream& in, std::ostream& out);
}  // namespace app
