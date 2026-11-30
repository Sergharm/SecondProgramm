#pragma once
#include <cstddef>
#include <string>
#include <vector>

#include "forward_list.h"

// Хеш-таблица с цепочками: каждая корзина — односвязный список.
// Элемент хранится в корзине строкой "ключ<TAB>значение".
class HashTable {
public:
    explicit HashTable(std::size_t cap = 16);

    void insert(const std::string& key, const std::string& value);  // заменяет значение
    bool contains(const std::string& key) const;
    std::string get(const std::string& key) const;  // std::out_of_range, если ключа нет
    bool remove(const std::string& key);
    std::size_t size() const { return sz_; }
    std::size_t capacity() const { return buckets_.size(); }

    std::vector<std::string> items() const;  // записи "ключ<TAB>значение"
    std::string toString() const;
    void save(const std::string& filename) const;
    void load(const std::string& filename);

    static std::size_t hashFunc(const std::string& key, std::size_t cap);

private:
    std::vector<ForwardList> buckets_;
    std::size_t sz_ = 0;
};
