#include <filesystem>
#include <sstream>
#include <string>
#include <string_view>

#include "app.h"
#include "catch_amalgamated.hpp"
#include "hash_set.h"

namespace {

std::string runMenu(const std::string& commands) {
    std::istringstream in(commands);
    std::ostringstream out;
    REQUIRE(app::run(in, out) == 0);
    return out.str();
}

void checkOutput(const std::string& text, std::initializer_list<std::string_view> expected) {
    REQUIRE(text.find("Ошибка") == std::string::npos);
    for (const auto part : expected) {
        INFO(part);
        REQUIRE(text.find(part) != std::string::npos);
    }
}

}  // namespace

TEST_CASE("Меню: операции массива и двух списков", "[app]") {
    checkOutput(runMenu("1\n5\n0\none\n1\ntwo\n5\n1\nmiddle\n6\n1\n7\n1\nchanged\n8\n0\n9\n2\n0\n0\n"),
                {"Значение: middle", "Длина: 2", "[changed, two]"});
    for (const int list : {2, 3}) {
        const std::string find = list == 2 ? "4\n" : "6\n";
        const std::string commands = std::to_string(list) +
            "\n1\nx\n7\nx\nleft\n8\nx\nright\n14\n15\n16\n1\n" + find +
            "right\n11\nx\n12\nx\n2\nhead\n1\ntail\n9\n10\n13\nx\n17\n0\n0\n";
        checkOutput(runMenu(commands), {"Голова: left", "Хвост: right", "Значение: x",
                                        "найдено, индекс: 2", "Удалено: head", "Удалено: tail", "Длина: 0"});
    }
    REQUIRE(runMenu("1\n6\n-1\n0\n0\n").find("Ошибка") != std::string::npos);
}

TEST_CASE("Меню: стек, очередь, хеш-таблицы и деревья", "[app]") {
    checkOutput(runMenu("4\n1\na\n1\nb\n6\n2\n0\n5\n1\na\n1\nb\n6\n2\n0\n0\n"),
                {"Вершина: b", "Снято: b", "Первый элемент: a", "Извлечено: a"});
    checkOutput(runMenu("6\n1\nk\nv\n7\nk\n6\nk\n8\n0\n10\n1\nk\nv\n7\nk\n8\n0\n11\n1\nk\nv\n7\nk\n8\n0\n0\n"),
                {"есть\n", "Удалено\n", "Записей: 0", "Записей: 1"});
    checkOutput(runMenu("7\n1\n5\n1\n2\n6\n5\n7\n8\n3\n0\n8\n1\n7\n9\n0\n0\n"),
                {"Дерево сбалансировано", "Высота: 1", "AVLTree (in-order): 2", "Дерево полное"});
}

TEST_CASE("Меню: операции над множествами и сохранение результата", "[app][io]") {
    const auto directory = std::filesystem::temp_directory_path();
    const auto otherPath = (directory / "lab3_menu_other_set.bin").string();
    const auto resultPath = (directory / "lab3_menu_difference.bin").string();
    HashSet other;
    other.insert("shared");
    other.insert("other");
    other.save(otherPath);

    const auto commands = "9\n1\none\n1\nshared\n7\n" + otherPath + "\n\n8\n" + otherPath +
        "\n\n9\n" + otherPath + "\n" + resultPath + "\n10\n0\n0\n";
    checkOutput(runMenu(commands), {"Элементов в результате: 3", "Элементов в результате: 1", "Элементов: 2"});
    HashSet result;
    result.load(resultPath);
    REQUIRE(result.contains("one"));
    REQUIRE(result.size() == 1);
    std::filesystem::remove(otherPath);
    std::filesystem::remove(resultPath);
}
