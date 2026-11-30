#include "hash_table.h"

#include <stdexcept>
#include <utility>

#include "storage.h"
#include "text_io.h"

namespace {
const char kSep = '\t';

std::string keyOf(const std::string& entry) { return entry.substr(0, entry.find(kSep)); }
std::string valueOf(const std::string& entry) { return entry.substr(entry.find(kSep) + 1); }
}  // namespace

HashTable::HashTable(std::size_t cap) : buckets_(cap == 0 ? 1 : cap) {}

std::size_t HashTable::hashFunc(const std::string& key, std::size_t cap) {
    std::size_t h = 0;
    for (unsigned char c : key) {
        h = h * 31 + c;
    }
    return h % (cap == 0 ? 1 : cap);
}

void HashTable::insert(const std::string& key, const std::string& value) {
    if (key.empty() || key.find(kSep) != std::string::npos) {
        throw std::invalid_argument("key must be non-empty and contain no tabs");
    }
    const std::string entry = key + kSep + value;
    textio::validateValue(entry);

    ForwardList& bucket = buckets_[hashFunc(key, buckets_.size())];
    for (const auto& item : bucket.items()) {
        if (keyOf(item) == key) {
            bucket.remove(item);
            --sz_;
            break;
        }
    }
    bucket.push_back(entry);
    ++sz_;
}

bool HashTable::contains(const std::string& key) const {
    for (const auto& item : buckets_[hashFunc(key, buckets_.size())].items()) {
        if (keyOf(item) == key) {
            return true;
        }
    }
    return false;
}

bool HashTable::remove(const std::string& key) {
    ForwardList& bucket = buckets_[hashFunc(key, buckets_.size())];
    for (const auto& item : bucket.items()) {
        if (keyOf(item) == key) {
            bucket.remove(item);
            --sz_;
            return true;
        }
    }
    return false;
}

std::string HashTable::get(const std::string& key) const {
    for (const auto& item : buckets_[hashFunc(key, buckets_.size())].items()) {
        if (keyOf(item) == key) {
            return valueOf(item);
        }
    }
    throw std::out_of_range("key not found: " + key);
}

std::vector<std::string> HashTable::items() const {
    std::vector<std::string> out;
    for (const auto& bucket : buckets_) {
        for (const auto& item : bucket.items()) {
            out.push_back(item);
        }
    }
    return out;
}

std::string HashTable::toString() const {
    std::string out = "HashTable:";
    if (sz_ == 0) {
        return out + " empty";
    }
    for (const auto& item : items()) {
        out += "\n  " + keyOf(item) + ": " + valueOf(item);
    }
    return out;
}

void HashTable::save(const std::string& filename) const { storage::save(filename, items(), 'H'); }

void HashTable::load(const std::string& filename) {
    HashTable loaded(capacity());
    for (const auto& line : storage::load(filename, 'H')) {
        if (line.find(kSep) == std::string::npos) {
            throw std::runtime_error("bad line in hash table file: " + line);
        }
        loaded.insert(keyOf(line), valueOf(line));
    }
    buckets_.swap(loaded.buckets_);
    std::swap(sz_, loaded.sz_);
}
