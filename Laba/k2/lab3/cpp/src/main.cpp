#include <iostream>

#include "app.h"

int main(int argc, char** argv) {
    if (argc > 1) {
        return app::runCommand({argv + 1, argv + argc}, std::cout, std::cerr);
    }
    return app::run(std::cin, std::cout);
}
