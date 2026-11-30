#pragma once

#include <cstddef>
#include <string>
#include <utility>
#include <vector>

class OpenTable {
public:
    explicit OpenTable(bool doubleHashing, std::size_t capacity = 16);
    void insert(const std::string& key, const std::string& value);
    std::string get(const std::string& key) const;
    bool contains(const std::string& key) const;
    bool remove(const std::string& key);
    std::size_t size() const { return size_; }
    std::size_t capacity() const { return slots_.size(); }
    std::vector<std::string> items() const;
    void save(const std::string& filename) const;
    void load(const std::string& filename);

private:
    enum class State { Empty, Occupied, Deleted };
    struct Slot {
        std::string key;
        std::string value;
        State state = State::Empty;
    };
    std::pair<std::size_t, bool> find(const std::string& key) const;
    void grow();

    bool doubleHashing_;
    std::vector<Slot> slots_;
    std::size_t size_ = 0;
};
