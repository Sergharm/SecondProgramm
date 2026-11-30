#include <string>

#include "array.h"
#include "avl_tree.h"
#include "catch_amalgamated.hpp"
#include "complete_binary_tree.h"
#include "doubly_list.h"
#include "forward_list.h"
#include "hash_set.h"
#include "hash_table.h"
#include "open_table.h"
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

    BENCHMARK("HashSet::insert") {
        HashSet s;
        // Повторяющаяся последовательность из 1 000 уникальных ключей.
        for (int i = 0; i < kN; ++i) s.insert("k" + std::to_string(i % 1000));
        return s.size();
    };

    BENCHMARK("OpenTable::insert (linear)") {
        OpenTable t(false, kN);
        for (int i = 0; i < kN; ++i) t.insert("k" + std::to_string(i), "v");
        return t.size();
    };

    BENCHMARK("OpenTable::insert (double)") {
        OpenTable t(true, kN);
        for (int i = 0; i < kN; ++i) t.insert("k" + std::to_string(i), "v");
        return t.size();
    };

    BENCHMARK("AVLTree::insert") {
        AVLTree t;
        for (int i = 0; i < kN; ++i) t.insert(i);
        return t.size();
    };

    BENCHMARK("CompleteBinaryTree::insert") {
        CompleteBinaryTree t;
        for (int i = 0; i < kN; ++i) t.insert(i);
        return t.size();
    };
}
