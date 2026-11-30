#include <string>

#include "array.h"
#include "avl_tree.h"
#include "catch_amalgamated.hpp"
#include "doubly_list.h"
#include "forward_list.h"
#include "hash_table.h"
#include "queue.h"
#include "stack.h"

// Запуск: ./build/tests "[bench]"  (N = 10000 элементов)
static constexpr int kN = 10000;

TEST_CASE("Бенчмарки структур (N = 10000)", "[bench]") {
    BENCHMARK("Array::push_back") {
        Array a;
        for (int i = 0; i < kN; ++i) a.push_back("v");
        return a.size();
    };

    BENCHMARK("ForwardList::push_back") {
        ForwardList l;
        for (int i = 0; i < kN; ++i) l.push_back("v");
        return l.size();
    };

    BENCHMARK("DoublyList::push_back") {
        DoublyList l;
        for (int i = 0; i < kN; ++i) l.push_back("v");
        return l.size();
    };

    BENCHMARK("Stack::push") {
        Stack s(kN);
        for (int i = 0; i < kN; ++i) s.push("v");
        return s.size();
    };

    BENCHMARK("Queue::push") {
        Queue q(kN);
        for (int i = 0; i < kN; ++i) q.push("v");
        return q.size();
    };

    BENCHMARK("HashTable::insert") {
        HashTable h(kN);
        for (int i = 0; i < kN; ++i) h.insert("k" + std::to_string(i), "v");
        return h.size();
    };

    BENCHMARK("AVLTree::insert") {
        AVLTree t;
        for (int i = 0; i < kN; ++i) t.insert(i);
        return t.size();
    };
}
