#include <filesystem>
#include <fstream>
#include <iterator>
#include <stdexcept>
#include <string>
#include <vector>

#include "array.h"
#include "catch_amalgamated.hpp"
#include "complete_binary_tree.h"
#include "hash_table.h"
#include "storage.h"

namespace {
class TempFile {
public:
    const std::filesystem::path path;

    explicit TempFile(const char* name) : path(std::filesystem::temp_directory_path() / name) {}
    ~TempFile() {
        std::error_code error;
        std::filesystem::remove(path, error);
    }

    void write(const std::string& bytes) const {
        std::ofstream out(path, std::ios::binary);
        out.write(bytes.data(), static_cast<std::streamsize>(bytes.size()));
        out.close();
        REQUIRE(out.good());
    }

    std::string read() const {
        std::ifstream in(path, std::ios::binary);
        REQUIRE(in.good());
        return {std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
    }
};
}  // namespace

TEST_CASE("C++: бинарный файл содержит сигнатуру, размеры и байты записей", "[storage]") {
    const TempFile file("lab3_cpp_records.bin");
    const std::vector<std::string> records = {"", "текст", std::string("a\0b", 3)};
    storage::save(file.path.string(), records, 'A');
    const auto bytes = file.read();
    REQUIRE(bytes.substr(0, 13) == std::string("LR3BA\3\0\0\0\0\0\0\0", 13));
    REQUIRE(bytes.substr(13, 4) == std::string(4, '\0'));
    REQUIRE(bytes.substr(17, 4) == std::string("\12\0\0\0", 4));
    REQUIRE(storage::load(file.path.string(), 'A') == records);
    REQUIRE_THROWS_AS(storage::load(file.path.string(), 'K'), std::runtime_error);

    storage::save(file.path.string(), {}, 'A');
    REQUIRE(storage::load(file.path.string(), 'A').empty());
}

TEST_CASE("C++: повреждённые бинарные записи оставляют массив прежним", "[storage]") {
    const TempFile file("lab3_cpp_corrupt.bin");
    Array array;
    array.push_back("old");
    storage::save(file.path.string(), {"abc"}, 'A');
    const std::string valid = file.read();

    std::string badType = valid;
    badType[4] = '?';
    std::string badCount = valid;
    badCount[5] = '\10';
    std::string badSize = valid;
    badSize[13] = '\20';
    const std::vector<std::string> damaged = {
        badType, badCount, badSize, valid.substr(0, 7), valid.substr(0, valid.size() - 1),
        valid + "extra",
    };
    for (const auto& bytes : damaged) {
        file.write(bytes);
        REQUIRE_THROWS_AS(array.load(file.path.string()), std::runtime_error);
        REQUIRE(array.items() == std::vector<std::string>{"old"});
    }
}

TEST_CASE("C++: прежние текстовые файлы поддерживают CRLF и пустые строки", "[storage]") {
    const TempFile legacy("lab3_cpp_legacy.data");
    legacy.write("first\r\n\r\nlast\n");
    Array array;
    array.load(legacy.path.string());
    REQUIRE(array.items() == std::vector<std::string>{"first", "", "last"});

    const TempFile text("lab3_cpp_explicit.txt");
    array.save(text.path.string());
    REQUIRE(text.read() == "first\n\nlast\n");
    const TempFile missing("lab3_cpp_missing_parent");
    const auto impossible = (missing.path / "save.bin").string();
    REQUIRE_THROWS_AS(array.save(impossible), std::runtime_error);

    HashTable hash;
    hash.insert("old", "value");
    legacy.write("new\tvalue\ninvalid\n");
    REQUIRE_THROWS_AS(hash.load(legacy.path.string()), std::runtime_error);
    REQUIRE(hash.size() == 1);
    REQUIRE(hash.get("old") == "value");
}

TEST_CASE("C++: полное дерево сохраняет порядок уровней и дубликаты", "[complete-tree]") {
    using Order = CompleteBinaryTree::Order;
    CompleteBinaryTree tree;
    REQUIRE(tree.keys(Order::In).empty());
    for (int key : {7, 3, 7, -1, 4, 5}) {
        tree.insert(key);
    }
    REQUIRE(tree.size() == 6);
    REQUIRE(tree.contains(-1));
    REQUIRE_FALSE(tree.contains(8));
    REQUIRE(tree.keys() == std::vector<int>{7, 3, 7, -1, 4, 5});
    REQUIRE(tree.keys(Order::In) == std::vector<int>{-1, 3, 4, 7, 5, 7});
    REQUIRE(tree.keys(Order::Pre) == std::vector<int>{7, 3, -1, 4, 7, 5});
    REQUIRE(tree.keys(Order::Post) == std::vector<int>{-1, 4, 3, 5, 7, 7});

    const TempFile file("lab3_cpp_complete_tree.bin");
    tree.save(file.path.string());
    CompleteBinaryTree restored;
    restored.load(file.path.string());
    REQUIRE(restored.keys() == tree.keys());
    file.write("9\n3x\n");
    REQUIRE_THROWS_AS(restored.load(file.path.string()), std::runtime_error);
    REQUIRE(restored.keys() == tree.keys());
}
