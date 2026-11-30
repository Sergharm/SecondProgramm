#include <stdexcept>
#include <string>
#include <vector>

#include "array.h"
#include "avl_tree.h"
#include "catch_amalgamated.hpp"
#include "complete_binary_tree.h"
#include "doubly_list.h"
#include "forward_list.h"
#include "hash_set.h"

TEST_CASE("Массив: вставка, замена и удаление", "[array]") {
    Array array(2);
    array.push_back("first");
    array.push_back("last");
    array.insert(1, array.at(0));
    array.insert(array.size(), "end");
    array.set(1, "middle");
    array.remove_at(0);
    array.remove_at(array.size() - 1);
    REQUIRE(array.items() == std::vector<std::string>{"middle", "last"});
    REQUIRE_THROWS_AS(array.insert(3, "value"), std::out_of_range);
    REQUIRE_THROWS_AS(array.set(2, "value"), std::out_of_range);
    REQUIRE_THROWS_AS(array.remove_at(2), std::out_of_range);
    REQUIRE_THROWS_AS(array.insert(1, "invalid\n"), std::invalid_argument);
    REQUIRE_THROWS_AS(array.set(0, "invalid\n"), std::invalid_argument);
    REQUIRE(array.items() == std::vector<std::string>{"middle", "last"});
}

TEMPLATE_TEST_CASE("Списки: операции относительно первого совпадения", "[lists]", ForwardList, DoublyList) {
    TestType list;
    REQUIRE_THROWS_AS(list.front(), std::underflow_error);
    REQUIRE_THROWS_AS(list.back(), std::underflow_error);
    REQUIRE_THROWS_AS(list.pop_front(), std::underflow_error);
    REQUIRE_THROWS_AS(list.pop_back(), std::underflow_error);
    REQUIRE_THROWS_AS(list.at(0), std::out_of_range);
    REQUIRE_FALSE(list.insert_before("missing", "x"));
    REQUIRE_FALSE(list.insert_after("missing", "x"));
    REQUIRE_FALSE(list.remove_before("missing"));
    REQUIRE_FALSE(list.remove_after("missing"));
    REQUIRE_FALSE(list.remove("missing"));
    REQUIRE_FALSE(list.index_of("missing").has_value());

    list.push_back("target");
    REQUIRE(list.insert_before("target", "left"));
    REQUIRE(list.insert_after("target", "right"));
    list.push_back("target");
    REQUIRE(list.insert_after("target", "first neighbor"));
    REQUIRE(list.items() == std::vector<std::string>{"left", "target", "first neighbor", "right", "target"});
    REQUIRE(list.front() == "left");
    REQUIRE(list.back() == "target");
    REQUIRE(list.at(1) == "target");
    REQUIRE(list.at(2) == "first neighbor");
    REQUIRE(list.at(3) == "right");
    REQUIRE(list.find("target"));
    REQUIRE(list.index_of("target") == 1);
    REQUIRE_THROWS_AS(list.insert_before("target", "broken\n"), std::invalid_argument);
    REQUIRE(list.remove_before("target"));
    REQUIRE_FALSE(list.remove_before("target"));
    REQUIRE(list.remove_after("target"));
    REQUIRE(list.remove("target"));
    REQUIRE(list.items() == std::vector<std::string>{"right", "target"});
    REQUIRE(list.remove_before("target"));
    REQUIRE_FALSE(list.remove_after("target"));
    REQUIRE(list.insert_after("target", "new tail"));
    REQUIRE(list.pop_back() == "new tail");
    REQUIRE(list.pop_back() == "target");
    REQUIRE(list.empty());
    list.push_back("new head");
    REQUIRE(list.pop_front() == "new head");
    list.push_front("again");
    REQUIRE(list.front() == "again");
    REQUIRE(list.back() == "again");
    REQUIRE(list.size() == 1);
}

TEST_CASE("АВЛ-дерево: удаление узлов и сохранение баланса", "[avl]") {
    AVLTree tree;
    REQUIRE(tree.is_balanced());
    for (const int key : {4, 2, 6, 1, 3, 5, 7, 8}) {
        tree.insert(key);
    }
    REQUIRE(tree.remove(4));
    REQUIRE(tree.keys() == std::vector<int>{1, 2, 3, 5, 6, 7, 8});
    REQUIRE_FALSE(tree.remove(4));
    REQUIRE(tree.is_balanced());
    for (const int key : {1, 7, 2, 8, 3, 6, 5}) {
        REQUIRE(tree.remove(key));
        REQUIRE_FALSE(tree.contains(key));
        REQUIRE(tree.is_balanced());
    }
    REQUIRE(tree.empty());
    REQUIRE(tree.height() == 0);
}

TEST_CASE("Полнота дерева сохраняется на частично заполненном последнем уровне", "[complete-tree]") {
    CompleteBinaryTree tree;
    REQUIRE(tree.is_complete());
    for (const int key : {2, 2, 9, 1, 0}) {
        tree.insert(key);
        REQUIRE(tree.is_complete());
    }
}

TEST_CASE("Множества: объединение, пересечение и направленная разность", "[hash][set]") {
    HashSet a;
    a.insert("one");
    a.insert("two");
    HashSet b;
    b.insert("two");
    b.insert("three");

    const auto combined = a.union_with(b);
    REQUIRE(combined.size() == 3);
    REQUIRE(combined.contains("one"));
    REQUIRE(combined.contains("two"));
    REQUIRE(combined.contains("three"));
    REQUIRE(a.intersection(b).items() == std::vector<std::string>{"two"});
    REQUIRE(a.difference(b).items() == std::vector<std::string>{"one"});
    REQUIRE(b.difference(a).items() == std::vector<std::string>{"three"});
    REQUIRE(a.difference(a).size() == 0);
    REQUIRE(a.intersection(HashSet{}).size() == 0);
    REQUIRE(a.size() == 2);
    REQUIRE(b.size() == 2);
}
