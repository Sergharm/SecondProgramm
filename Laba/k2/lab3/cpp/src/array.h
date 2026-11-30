#pragma once
#include <cstddef>
#include <string>
#include <vector>

// Динамический массив строк (владеет памятью: правило трёх).
class Array {
public:
    explicit Array(std::size_t cap = 4);
    Array(const Array& other);
    Array& operator=(const Array& other);
    ~Array();

    void push_back(const std::string& value);
    void insert(std::size_t index, const std::string& value);  // допускает index == size()
    void set(std::size_t index, const std::string& value);
    void remove_at(std::size_t index);
    const std::string& at(std::size_t index) const;  // std::out_of_range
    std::size_t size() const { return sz_; }
    std::size_t capacity() const { return capacity_; }

    std::vector<std::string> items() const;
    std::string toString() const;
    void save(const std::string& filename) const;
    void load(const std::string& filename);

private:
    void check_index(std::size_t index) const;
    void grow(std::size_t newCap);

    std::string* data_;
    std::size_t sz_;
    std::size_t capacity_;
};
