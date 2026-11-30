#include "hash_set.h"

#include <utility>

#include "storage.h"

bool HashSet::insert(const std::string& value) {
    if (contains(value)) {
        return false;
    }
    table_.insert(value, "");
    return true;
}

bool HashSet::contains(const std::string& value) const { return table_.contains(value); }
bool HashSet::remove(const std::string& value) { return table_.remove(value); }

std::vector<std::string> HashSet::items() const {
    auto records = table_.items();
    for (auto& record : records) {
        record.pop_back();  // разделитель перед пустым значением
    }
    return records;
}

HashSet HashSet::union_with(const HashSet& other) const {
    HashSet result = *this;
    for (const auto& value : other.items()) {
        result.insert(value);
    }
    return result;
}

HashSet HashSet::intersection(const HashSet& other) const {
    HashSet result;
    for (const auto& value : items()) {
        if (other.contains(value)) {
            result.insert(value);
        }
    }
    return result;
}

HashSet HashSet::difference(const HashSet& other) const {
    HashSet result;
    for (const auto& value : items()) {
        if (!other.contains(value)) {
            result.insert(value);
        }
    }
    return result;
}

void HashSet::save(const std::string& filename) const { storage::save(filename, items(), 'S'); }

void HashSet::load(const std::string& filename) {
    HashSet loaded;
    for (const auto& record : storage::load(filename, 'S')) {
        loaded.insert(record);
    }
    std::swap(table_, loaded.table_);
}
