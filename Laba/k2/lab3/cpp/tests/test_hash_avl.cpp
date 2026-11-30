#include <cstdio>
#include <filesystem>
#include <stdexcept>
#include <string>

#include "avl_tree.h"
#include "catch_amalgamated.hpp"
#include "hash_table.h"

namespace {
std::string tmpFile(const std::string& name) {
    return (std::filesystem::temp_directory_path() / ("oop_lab3_" + name)).string();
}
}  // namespace

TEST_CASE("HashTable: вставка, получение, замена значения", "[hash]") {
    HashTable h(4);
    REQUIRE(h.size() == 0);
    REQUIRE(h.toString() == "HashTable: empty");
    h.insert("one", "1");
    h.insert("two", "2");
    h.insert("one", "uno");  // замена, размер не меняется
    REQUIRE(h.size() == 2);
    REQUIRE(h.get("one") == "uno");
    REQUIRE(h.contains("two"));
    REQUIRE_FALSE(h.contains("three"));
    REQUIRE_THROWS_AS(h.get("three"), std::out_of_range);
    REQUIRE_THROWS_AS(h.insert("", "x"), std::invalid_argument);
    REQUIRE_THROWS_AS(h.insert("a\tb", "x"), std::invalid_argument);
}

TEST_CASE("HashTable: хеш-функция в пределах ёмкости", "[hash]") {
    REQUIRE(HashTable::hashFunc("abc", 7) < 7);
    REQUIRE(HashTable::hashFunc("abc", 0) == 0);
    REQUIRE(HashTable::hashFunc("abc", 16) == HashTable::hashFunc("abc", 16));
}

TEST_CASE("HashTable: коллизии в одной корзине", "[hash]") {
    HashTable h(1);  // все ключи в одной цепочке
    h.insert("k1", "v1");
    h.insert("k2", "v2");
    h.insert("k3", "v3");
    REQUIRE(h.get("k1") == "v1");
    REQUIRE(h.get("k3") == "v3");
    REQUIRE(h.items().size() == 3);
    REQUIRE(h.capacity() == 1);
}

TEST_CASE("HashTable: сохранение и загрузка", "[hash][serial]") {
    HashTable h(8);
    h.insert("name", "Ivan\tTab");  // значение может содержать табуляцию
    const auto file = tmpFile("hash.txt");
    h.save(file);

    HashTable loaded(8);
    loaded.load(file);
    REQUIRE(loaded.get("name") == "Ivan\tTab");
    REQUIRE(loaded.size() == 1);
    std::remove(file.c_str());
    REQUIRE_THROWS_AS(loaded.load(file), std::runtime_error);
}

TEST_CASE("HashTable: файл с плохой строкой отвергается", "[hash][serial]") {
    const auto file = tmpFile("hash_bad.txt");
    {
        std::FILE* f = std::fopen(file.c_str(), "w");
        std::fputs("no-separator\n", f);
        std::fclose(f);
    }
    HashTable h(8);
    REQUIRE_THROWS_AS(h.load(file), std::runtime_error);
    std::remove(file.c_str());
}

TEST_CASE("AVLTree: вставка, поиск и балансировка", "[avl]") {
    AVLTree t;
    REQUIRE(t.empty());
    REQUIRE(t.toString() == "AVLTree (in-order):");
    // Монотонная вставка без балансировки дала бы высоту 10
    for (int i = 1; i <= 10; ++i) {
        t.insert(i);
    }
    REQUIRE(t.size() == 10);
    REQUIRE(t.height() <= 4);
    REQUIRE(t.contains(7));
    REQUIRE_FALSE(t.contains(42));
    t.insert(7);  // дубликат
    REQUIRE(t.size() == 10);
    REQUIRE(t.keys() == std::vector<int>{1, 2, 3, 4, 5, 6, 7, 8, 9, 10});
}

TEST_CASE("AVLTree: все четыре поворота", "[avl]") {
    AVLTree rr;  // правый поворот
    for (int k : {3, 2, 1}) rr.insert(k);
    REQUIRE(rr.keys() == std::vector<int>{1, 2, 3});
    REQUIRE(rr.height() == 2);

    AVLTree ll;  // левый поворот
    for (int k : {1, 2, 3}) ll.insert(k);
    REQUIRE(ll.height() == 2);

    AVLTree lr;  // левый-правый
    for (int k : {3, 1, 2}) lr.insert(k);
    REQUIRE(lr.keys() == std::vector<int>{1, 2, 3});
    REQUIRE(lr.height() == 2);

    AVLTree rl;  // правый-левый
    for (int k : {1, 3, 2}) rl.insert(k);
    REQUIRE(rl.keys() == std::vector<int>{1, 2, 3});
    REQUIRE(rl.height() == 2);
}

TEST_CASE("AVLTree: сохранение, загрузка и очистка", "[avl][serial]") {
    AVLTree t;
    for (int k : {5, -1, 9}) t.insert(k);
    REQUIRE(t.toString() == "AVLTree (in-order): -1 5 9");
    const auto file = tmpFile("avl.txt");
    t.save(file);

    AVLTree loaded;
    loaded.insert(100);
    loaded.load(file);
    REQUIRE(loaded.keys() == std::vector<int>{-1, 5, 9});
    loaded.clear();
    REQUIRE(loaded.empty());
    REQUIRE(loaded.height() == 0);

    {
        std::FILE* f = std::fopen(file.c_str(), "w");
        std::fputs("12x\n", f);
        std::fclose(f);
    }
    REQUIRE_THROWS_AS(loaded.load(file), std::runtime_error);
    std::remove(file.c_str());
}
