#pragma once

#include "hash_table.h"

class HashSet {
public:
    bool insert(const std::string& value);
    bool contains(const std::string& value) const;
    bool remove(const std::string& value);
    std::size_t size() const { return table_.size(); }
    std::vector<std::string> items() const;
    void save(const std::string& filename) const;
    void load(const std::string& filename);

private:
    HashTable table_;
};
