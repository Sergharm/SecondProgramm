#include <cstdio>
#include <filesystem>
#include <stdexcept>
#include <string>

#include "array.h"
#include "catch_amalgamated.hpp"
#include "doubly_list.h"
#include "forward_list.h"
#include "queue.h"
#include "stack.h"

namespace {
std::string tmpFile(const std::string& name) {
    return (std::filesystem::temp_directory_path() / ("oop_lab3_" + name)).string();
}
}  // namespace

TEST_CASE("Array: добавление, рост и копирование", "[array]") {
    Array a(1);
    a.push_back("A");
    a.push_back("B");  // вызывает рост
    REQUIRE(a.size() == 2);
    REQUIRE(a.capacity() >= 2);
    REQUIRE(a.at(1) == "B");
    REQUIRE(a.toString() == "[A, B]");
    REQUIRE_THROWS_AS(a.at(2), std::out_of_range);

    Array copy(a);
    copy.push_back("C");
    REQUIRE(a.size() == 2);
    REQUIRE(copy.size() == 3);

    Array assigned;
    assigned = copy;
    REQUIRE(assigned.toString() == "[A, B, C]");
    assigned = assigned;  // самоприсваивание
    REQUIRE(assigned.size() == 3);
}

TEST_CASE("Array: сохранение и загрузка", "[array][serial]") {
    const auto file = tmpFile("array.txt");
    Array a;
    a.push_back("x");
    a.push_back("y");
    a.save(file);

    Array b;
    b.load(file);
    REQUIRE(b.toString() == "[x, y]");
    std::remove(file.c_str());
    REQUIRE_THROWS_AS(b.load(file), std::runtime_error);
    REQUIRE_THROWS_AS(a.push_back("bad\nvalue"), std::invalid_argument);
}

TEST_CASE("ForwardList: push_back, push_front, поиск, удаление", "[forward]") {
    ForwardList l;
    REQUIRE(l.empty());
    REQUIRE(l.toString() == "List: empty");
    l.push_back("b");
    l.push_front("a");
    l.push_back("c");
    REQUIRE(l.size() == 3);
    REQUIRE(l.toString() == "List: a -> b -> c -> nullptr");
    REQUIRE(l.find("b"));
    REQUIRE_FALSE(l.find("z"));
    REQUIRE(l.remove("c"));  // хвост
    REQUIRE(l.remove("a"));  // голова
    REQUIRE_FALSE(l.remove("zz"));
    REQUIRE(l.size() == 1);
    l.push_back("d");  // хвост обновился после удаления
    REQUIRE(l.items() == std::vector<std::string>{"b", "d"});
}

TEST_CASE("ForwardList: копирование и сохранение", "[forward][serial]") {
    ForwardList l;
    l.push_back("p");
    l.push_back("q");
    ForwardList copy(l);
    copy = l;
    copy = copy;
    REQUIRE(copy.items() == l.items());

    const auto file = tmpFile("flist.txt");
    l.save(file);
    ForwardList loaded;
    loaded.push_back("old");
    loaded.load(file);
    REQUIRE(loaded.items() == std::vector<std::string>{"p", "q"});
    std::remove(file.c_str());
}

TEST_CASE("DoublyList: push_back, push_front, вывод и сохранение", "[doubly]") {
    DoublyList l;
    REQUIRE(l.toString() == "List: empty");
    l.push_back("2");
    l.push_front("1");
    l.push_back("3");
    REQUIRE(l.size() == 3);
    REQUIRE(l.toString() == "List: 1 <-> 2 <-> 3 <-> nullptr");

    const auto file = tmpFile("dlist.txt");
    l.save(file);
    DoublyList loaded;
    loaded.load(file);
    REQUIRE(loaded.items() == std::vector<std::string>{"1", "2", "3"});
    std::remove(file.c_str());
    REQUIRE_THROWS_AS(loaded.push_back("bad\tline\nbreak"), std::invalid_argument);
}

TEST_CASE("Stack: LIFO, переполнение, пустой стек", "[stack]") {
    Stack s(2);
    REQUIRE_THROWS_AS(s.pop(), std::underflow_error);
    REQUIRE_THROWS_AS(s.top(), std::underflow_error);
    s.push("a");
    s.push("b");
    REQUIRE_THROWS_AS(s.push("c"), std::overflow_error);
    REQUIRE(s.top() == "b");
    REQUIRE(s.pop() == "b");
    REQUIRE(s.pop() == "a");
    REQUIRE(s.empty());
    REQUIRE(s.toString() == "Stack (top -> bottom): empty");
}

TEST_CASE("Stack: сохранение и загрузка сохраняют порядок", "[stack][serial]") {
    Stack s(5);
    s.push("low");
    s.push("high");
    REQUIRE(s.toString() == "Stack (top -> bottom): high low");
    const auto file = tmpFile("stack.txt");
    s.save(file);

    Stack loaded(5);
    loaded.load(file);
    REQUIRE(loaded.items() == std::vector<std::string>{"high", "low"});

    Stack tiny(1);
    REQUIRE_THROWS_AS(tiny.load(file), std::overflow_error);
    std::remove(file.c_str());
}

TEST_CASE("Queue: FIFO, переполнение, пустая очередь", "[queue]") {
    Queue q(2);
    REQUIRE_THROWS_AS(q.pop(), std::underflow_error);
    REQUIRE_THROWS_AS(q.front(), std::underflow_error);
    q.push("1");
    q.push("2");
    REQUIRE_THROWS_AS(q.push("3"), std::overflow_error);
    REQUIRE(q.front() == "1");
    REQUIRE(q.pop() == "1");
    REQUIRE(q.pop() == "2");
    REQUIRE(q.empty());
    REQUIRE(q.toString() == "Queue (front -> back): empty");
}

TEST_CASE("Queue: сохранение и загрузка", "[queue][serial]") {
    Queue q(3);
    q.push("a");
    q.push("b");
    const auto file = tmpFile("queue.txt");
    q.save(file);

    Queue loaded(3);
    loaded.push("stale");
    loaded.load(file);
    REQUIRE(loaded.toString() == "Queue (front -> back): a b");
    REQUIRE(loaded.pop() == "a");
    std::remove(file.c_str());

    Queue tiny(1);
    REQUIRE_THROWS_AS(tiny.load(file), std::runtime_error);
}
