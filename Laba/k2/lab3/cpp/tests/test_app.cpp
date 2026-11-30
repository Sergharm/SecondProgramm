#include <sstream>
#include <string>

#include "app.h"
#include "catch_amalgamated.hpp"

namespace {
std::string session(const std::string& input) {
    std::istringstream in(input);
    std::ostringstream out;
    app::run(in, out);
    return out.str();
}
}  // namespace

TEST_CASE("app: сразу выход", "[app]") {
    const auto out = session("0\n");
    REQUIRE(out.find("Выход из программы.") != std::string::npos);
}

TEST_CASE("app: неверный пункт главного меню", "[app]") {
    REQUIRE(session("abc\n99\n0\n").find("Неверный пункт") != std::string::npos);
}

TEST_CASE("app: работа с массивом", "[app]") {
    const auto out = session("1\n1\nhello\n2\n0\n0\n");
    REQUIRE(out.find("[hello]") != std::string::npos);
}

TEST_CASE("app: стек, ошибка пустого pop не роняет программу", "[app]") {
    const auto out = session("4\n2\n0\n0\n");
    REQUIRE(out.find("Ошибка: stack is empty") != std::string::npos);
}

TEST_CASE("app: хеш-таблица и АВЛ-дерево", "[app]") {
    const auto out = session("6\n1\nkey\nvalue\n2\nkey\n0\n7\n1\n5\n3\n0\n0\n");
    REQUIRE(out.find("value") != std::string::npos);
    REQUIRE(out.find("AVLTree (in-order): 5") != std::string::npos);
}

TEST_CASE("app: очередь и связные списки", "[app]") {
    REQUIRE(session("5\n1\nx\n3\n0\n0\n").find("Queue (front -> back): x") != std::string::npos);
    REQUIRE(session("2\n1\na\n2\nb\n3\n0\n0\n").find("List: b -> a -> nullptr") != std::string::npos);
    REQUIRE(session("3\n1\na\n2\nb\n3\n0\n0\n").find("List: b <-> a <-> nullptr") != std::string::npos);
}

TEST_CASE("app: поиск и неправильный ввод числа в АВЛ", "[app]") {
    REQUIRE(session("2\n4\nzz\n0\n0\n").find("нет") != std::string::npos);
    REQUIRE(session("7\n1\nxyz\n0\n0\n").find("Ошибка") != std::string::npos);
}
