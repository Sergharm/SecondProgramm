#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <string>

#include "catch_amalgamated.hpp"
#include "hash_set.h"
#include "open_table.h"

TEST_CASE("OpenTable: коллизии, удаление, рост и сохранение", "[hash][open]") {
    const bool doubleHashing = GENERATE(false, true);
    OpenTable table(doubleHashing, 3);
    REQUIRE(table.capacity() == 4);
    table.insert("a", "first");
    table.insert("e", "second");
    table.insert("i", "third");
    REQUIRE(table.remove("a"));
    REQUIRE_FALSE(table.remove("absent"));
    REQUIRE(table.get("e") == "second");
    table.insert("i", "updated");
    REQUIRE(table.size() == 2);
    table.insert("m", "fourth");
    for (int i = 0; i < 25; ++i) {
        table.insert("k" + std::to_string(i), "value");
    }
    REQUIRE(table.capacity() > 4);
    REQUIRE(table.get("i") == "updated");
    REQUIRE_THROWS_AS(table.get("a"), std::out_of_range);
    REQUIRE_THROWS_AS(table.insert("", "value"), std::invalid_argument);
    REQUIRE_THROWS_AS(table.insert("key", "line\nbreak"), std::invalid_argument);
    REQUIRE_THROWS_AS(OpenTable(false, static_cast<std::size_t>(-1)), std::length_error);

    const auto path = std::filesystem::temp_directory_path() / "lab3_open.bin";
    table.save(path.string());
    OpenTable restored(doubleHashing);
    restored.load(path.string());
    REQUIRE(restored.size() == table.size());
    REQUIRE(restored.get("e") == "second");
    REQUIRE_THROWS_AS(OpenTable(!doubleHashing).load(path.string()), std::runtime_error);
    std::ofstream(path) << "valid\tvalue\ninvalid\n";
    REQUIRE_THROWS_AS(restored.load(path.string()), std::runtime_error);
    REQUIRE(restored.get("e") == "second");
    std::filesystem::remove(path);
}

TEST_CASE("HashSet: уникальность, удаление и бинарное восстановление", "[hash][set]") {
    HashSet set;
    REQUIRE(set.insert("a"));
    REQUIRE_FALSE(set.insert("a"));
    REQUIRE(set.insert("b"));
    REQUIRE(set.remove("a"));
    REQUIRE_FALSE(set.contains("a"));
    REQUIRE_FALSE(set.remove("a"));
    REQUIRE(set.size() == 1);
    const auto path = std::filesystem::temp_directory_path() / "lab3_set.bin";
    set.save(path.string());
    HashSet restored;
    restored.load(path.string());
    REQUIRE(restored.items() == std::vector<std::string>{"b"});
    std::filesystem::remove(path);
}
