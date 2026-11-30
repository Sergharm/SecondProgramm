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

void HashSet::save(const std::string& filename) const { storage::save(filename, items(), 'S'); }

void HashSet::load(const std::string& filename) {
    HashSet loaded;
    for (const auto& record : storage::load(filename, 'S')) {
        loaded.insert(record);
    }
    std::swap(table_, loaded.table_);
}
