#include <cstdio>
#include <filesystem>
#include <sstream>
#include <string>

#include "app.h"
#include "catch_amalgamated.hpp"

namespace {
std::string runSession(const std::string& input) {
    std::istringstream in(input);
    std::ostringstream out;
    app::run(in, out);
    return out.str();
}

std::string tmpPath(const std::string& name) {
    return (std::filesystem::temp_directory_path() / ("oop_app_" + name)).string();
}
}  // namespace

TEST_CASE("app: сохранение и загрузка во всех структурах", "[app][io]") {
    const auto f = tmpPath("io.bin");
    // Номер структуры, добавление, сохранение, загрузка, выход из подменю, выход из меню
    const std::string scripts[] = {
        "1\n1\nx\n3\n" + f + "\n4\n" + f + "\n0\n0\n",       // Array
        "2\n1\nx\n5\n" + f + "\n6\n" + f + "\n0\n0\n",       // ForwardList
        "3\n1\nx\n4\n" + f + "\n5\n" + f + "\n0\n0\n",       // DoublyList
        "4\n1\nx\n4\n" + f + "\n5\n" + f + "\n0\n0\n",       // Stack
        "5\n1\nx\n4\n" + f + "\n5\n" + f + "\n0\n0\n",       // Queue
        "6\n1\nk\nv\n4\n" + f + "\n5\n" + f + "\n0\n0\n",    // HashTable
        "7\n1\n5\n4\n" + f + "\n5\n" + f + "\n0\n0\n",       // AVLTree
        "8\n1\n5\n4\n" + f + "\n5\n" + f + "\n0\n0\n",       // CompleteBinaryTree
    };
    for (const auto& script : scripts) {
        const auto out = runSession(script);
        REQUIRE(out.find("Ошибка") == std::string::npos);
    }
    std::remove(f.c_str());
}

TEST_CASE("app: обходы полного двоичного дерева", "[app]") {
    const auto out = runSession("8\n1\n9\n1\n2\n1\n7\n2\n2\n2\n8\n3\n6\n7\n8\n0\n0\n");
    REQUIRE(out.find("есть\n") != std::string::npos);
    REQUIRE(out.find("нет\n") != std::string::npos);
    REQUIRE(out.find("CompleteBinaryTree: 9 2 7\n") != std::string::npos);
    REQUIRE(out.find("CompleteBinaryTree: 2 9 7\n") != std::string::npos);
    REQUIRE(out.find("CompleteBinaryTree: 2 7 9\n") != std::string::npos);
}

TEST_CASE("app: вывод во всех структурах", "[app][io]") {
    REQUIRE(runSession("1\n2\n0\n0\n").find("[]") != std::string::npos);
    REQUIRE(runSession("2\n3\n0\n0\n").find("List: empty") != std::string::npos);
    REQUIRE(runSession("3\n3\n0\n0\n").find("List: empty") != std::string::npos);
    REQUIRE(runSession("4\n3\n0\n0\n").find("Stack (top -> bottom): empty") != std::string::npos);
    REQUIRE(runSession("5\n3\n0\n0\n").find("Queue (front -> back): empty") != std::string::npos);
    REQUIRE(runSession("6\n3\n0\n0\n").find("HashTable: empty") != std::string::npos);
    REQUIRE(runSession("7\n3\n0\n0\n").find("AVLTree (in-order):") != std::string::npos);
}

TEST_CASE("app: загрузка отсутствующего файла сообщает об ошибке", "[app][io]") {
    const auto missing = tmpPath("missing_xyz.txt");
    REQUIRE(runSession("1\n4\n" + missing + "\n0\n0\n").find("Ошибка") != std::string::npos);
    REQUIRE(runSession("4\n5\n" + missing + "\n0\n0\n").find("Ошибка") != std::string::npos);
    REQUIRE(runSession("6\n5\n" + missing + "\n0\n0\n").find("Ошибка") != std::string::npos);
    REQUIRE(runSession("7\n5\n" + missing + "\n0\n0\n").find("Ошибка") != std::string::npos);
}

TEST_CASE("app: неверный пункт подменю и конец ввода", "[app][io]") {
    REQUIRE(runSession("1\n99\n0\n0\n").find("Неверный пункт") != std::string::npos);
    REQUIRE(runSession("1\n").find("Array") != std::string::npos);  // конец ввода в подменю
    REQUIRE(runSession("").find("Лабораторная работа") != std::string::npos);  // конец ввода в главном меню
}
