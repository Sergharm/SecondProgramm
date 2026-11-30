#include <clocale>
#include <iostream>

#include "app.h"

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    // Консоль Windows по умолчанию не в UTF-8, поэтому русский текст выводился бы кракозябрами.
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif
    if (std::setlocale(LC_ALL, "ru_RU.UTF-8") == nullptr) {
        std::setlocale(LC_ALL, "");  // локаль не найдена: берём системную
    }
    return app::run(std::cin, std::cout);
}
