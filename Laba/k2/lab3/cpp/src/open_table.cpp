#include "open_table.h"

#include <stdexcept>

#include "hash_table.h"
#include "storage.h"
#include "text_io.h"

OpenTable::OpenTable(bool doubleHashing, std::size_t capacity) : doubleHashing_(doubleHashing) {
    std::size_t rounded = 2;
    while (rounded < capacity) {
        if (rounded > slots_.max_size() / 2) {
            throw std::length_error("hash table capacity is too large");
        }
        rounded *= 2;
    }
    slots_.resize(rounded);
}

std::pair<std::size_t, bool> OpenTable::find(const std::string& key) const {
    const auto mask = capacity() - 1;
    auto position = HashTable::hashFunc(key, capacity());
    std::size_t step = 1;
    if (doubleHashing_) {
        std::size_t hash = 7;
        for (unsigned char byte : key) {
            hash = hash * 131 + byte;
        }
        step = ((hash << 1) | 1) & mask;
    }
    auto firstDeleted = capacity();
    for (std::size_t i = 0; i < capacity(); ++i, position = (position + step) & mask) {
        const auto& slot = slots_[position];
        if (slot.state == State::Empty) {
            return {firstDeleted == capacity() ? position : firstDeleted, false};
        }
        if (slot.state == State::Occupied && slot.key == key) {
            return {position, true};
        }
        if (slot.state == State::Deleted && firstDeleted == capacity()) {
            firstDeleted = position;
        }
    }
    return {firstDeleted, false};
}

void OpenTable::grow() {
    OpenTable next(doubleHashing_, capacity() * 2);
    for (const auto& slot : slots_) {
        if (slot.state == State::Occupied) {
            next.insert(slot.key, slot.value);
        }
    }
    slots_.swap(next.slots_);
}

void OpenTable::insert(const std::string& key, const std::string& value) {
    if (key.empty() || key.find('\t') != std::string::npos) {
        throw std::invalid_argument("key must be non-empty and contain no tabs");
    }
    textio::validateValue(key);
    textio::validateValue(value);
    auto [position, found] = find(key);
    if (found) {
        slots_[position].value = value;
        return;
    }
    if (size_ >= capacity() - capacity() / 4) {
        grow();
        position = find(key).first;
    }
    slots_[position] = {key, value, State::Occupied};
    ++size_;
}

std::string OpenTable::get(const std::string& key) const {
    const auto [position, found] = find(key);
    if (!found) {
        throw std::out_of_range("key not found: " + key);
    }
    return slots_[position].value;
}

bool OpenTable::contains(const std::string& key) const { return find(key).second; }

bool OpenTable::remove(const std::string& key) {
    const auto [position, found] = find(key);
    if (found) {
        slots_[position] = {{}, {}, State::Deleted};
        --size_;
    }
    return found;
}

std::vector<std::string> OpenTable::items() const {
    std::vector<std::string> entries;
    entries.reserve(size_);
    for (const auto& slot : slots_) {
        if (slot.state == State::Occupied) {
            entries.push_back(slot.key + '\t' + slot.value);
        }
    }
    return entries;
}

void OpenTable::save(const std::string& filename) const {
    storage::save(filename, items(), doubleHashing_ ? 'P' : 'O');
}

void OpenTable::load(const std::string& filename) {
    OpenTable loaded(doubleHashing_, capacity());
    for (const auto& record : storage::load(filename, doubleHashing_ ? 'P' : 'O')) {
        const auto split = record.find('\t');
        if (split == std::string::npos) {
            throw std::runtime_error("invalid open hash table record");
        }
        loaded.insert(record.substr(0, split), record.substr(split + 1));
    }
    slots_.swap(loaded.slots_);
    size_ = loaded.size_;
}
