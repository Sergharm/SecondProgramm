#pragma once

#include <cstddef>
#include <string>
#include <vector>

// Узлы хранятся по уровням. Вставка занимает первое свободное место.
class CompleteBinaryTree {
public:
    enum class Order { Level, In, Pre, Post };

    void insert(int key);
    bool contains(int key) const;
    // Плотный массив ключей представляет дерево без пропусков слева направо.
    bool is_complete() const { return true; }
    std::size_t size() const { return keys_.size(); }
    std::vector<int> keys(Order order = Order::Level) const;
    std::string toString(Order order = Order::Level) const;
    void save(const std::string& filename) const;
    void load(const std::string& filename);

private:
    void traverse(std::size_t index, Order order, std::vector<int>& result) const;
    std::vector<int> keys_;
};
