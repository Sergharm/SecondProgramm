#include <filesystem>
#include <sstream>
#include <string>
#include <vector>

#include "app.h"
#include "catch_amalgamated.hpp"

TEST_CASE("CLI: запись и автоматическое чтение типов", "[app][commands]") {
    const auto path = (std::filesystem::temp_directory_path() / "lab3_cmd.bin").string();
    const std::vector<std::vector<std::string>> cases = {
        {"array", "second", "first"}, {"forward-list", "second", "first"},
        {"doubly-list", "second", "first"}, {"stack", "first", "second"},
        {"queue", "second", "first"}, {"hash", "k", "v"}, {"avl", "7", "2"},
        {"tree", "2", "7"}, {"set", "same", "same"}, {"open-linear", "k", "v"}, {"open-double", "k", "v"},
    };
    for (const auto& sample : cases) {
        std::ostringstream out, err;
        std::vector<std::string> args{"write", sample.front(), path};
        args.insert(args.end(), sample.begin() + 1, sample.end());
        REQUIRE(app::runCommand(args, out, err) == 0);
        REQUIRE(app::runCommand({"read", path}, out, err) == 0);
        REQUIRE(err.str().empty());
        REQUIRE(out.str().find(sample.front() + ":") != std::string::npos);
        if (sample.front() == "stack") {
            REQUIRE(out.str().find("stack: second first") != std::string::npos);
        }
        if (sample.front() == "set") {
            REQUIRE(out.str().find("set: same\n") != std::string::npos);
        }
    }
    std::ostringstream out, err;
    REQUIRE(app::runCommand({"write", "hash", path, "key"}, out, err) == 1);
    REQUIRE(app::runCommand({"write", "tree", path, "1x"}, out, err) == 1);
    REQUIRE(app::runCommand({"write", "unknown", path}, out, err) == 1);
    REQUIRE(app::runCommand({"read"}, out, err) == 1);
    REQUIRE(app::runCommand({"read", path + ".missing"}, out, err) == 1);
    std::filesystem::remove(path);
}

TEST_CASE("Меню: операции хеш-множества и открытой адресации", "[app]") {
    const auto path = (std::filesystem::temp_directory_path() / "lab3_submenu.bin").string();
    std::istringstream input("9\n1\nx\n2\nx\n4\n5\n" + path + "\n3\nx\n6\n" + path + "\n0\n"
        + "10\n1\nk\nv\n2\nk\n4\n5\n" + path + "\n3\nk\n6\n" + path + "\n0\n11\n0\n0\n");
    std::ostringstream output;
    REQUIRE(app::run(input, output) == 0);
    REQUIRE(output.str().find("Удалено") != std::string::npos);
    REQUIRE(output.str().find("k\tv") != std::string::npos);
    REQUIRE(output.str().find("Ошибка") == std::string::npos);
    std::filesystem::remove(path);
}
