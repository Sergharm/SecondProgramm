#include "array.h"

#include <algorithm>
#include <stdexcept>
#include <utility>

#include "storage.h"
#include "text_io.h"

Array::Array(std::size_t cap)
    : data_(new std::string[cap == 0 ? 1 : cap]), sz_(0), capacity_(cap == 0 ? 1 : cap) {}

Array::Array(const Array& other)
    : data_(new std::string[other.capacity_]), sz_(other.sz_), capacity_(other.capacity_) {
    for (std::size_t i = 0; i < sz_; ++i) {
        data_[i] = other.data_[i];
    }
}

Array& Array::operator=(const Array& other) {
    if (this != &other) {
        Array copy(other);
        std::swap(data_, copy.data_);
        std::swap(sz_, copy.sz_);
        std::swap(capacity_, copy.capacity_);
    }
    return *this;
}

Array::~Array() { delete[] data_; }

void Array::push_back(const std::string& value) {
    insert(sz_, value);
}

void Array::insert(std::size_t index, const std::string& value) {
    if (index > sz_) {
        throw std::out_of_range("Array index out of range");
    }
    textio::validateValue(value);
    std::string inserted = value;
    if (sz_ == capacity_) {
        grow(capacity_ * 2);
    }
    std::move_backward(data_ + index, data_ + sz_, data_ + sz_ + 1);
    data_[index] = std::move(inserted);
    ++sz_;
}

void Array::check_index(std::size_t index) const {
    if (index >= sz_) {
        throw std::out_of_range("Array index out of range");
    }
}

const std::string& Array::at(std::size_t index) const {
    check_index(index);
    return data_[index];
}

void Array::set(std::size_t index, const std::string& value) {
    check_index(index);
    textio::validateValue(value);
    data_[index] = value;
}

void Array::remove_at(std::size_t index) {
    check_index(index);
    std::move(data_ + index + 1, data_ + sz_, data_ + index);
    data_[--sz_].clear();
}

void Array::grow(std::size_t newCap) {
    auto* fresh = new std::string[newCap];
    for (std::size_t i = 0; i < sz_; ++i) {
        fresh[i] = std::move(data_[i]);
    }
    delete[] data_;
    data_ = fresh;
    capacity_ = newCap;
}

std::vector<std::string> Array::items() const {
    return std::vector<std::string>(data_, data_ + sz_);
}

std::string Array::toString() const {
    std::string out = "[";
    for (std::size_t i = 0; i < sz_; ++i) {
        out += (i ? ", " : "") + data_[i];
    }
    return out + "]";
}

void Array::save(const std::string& filename) const { storage::save(filename, items(), 'A'); }

void Array::load(const std::string& filename) {
    Array loaded(capacity_);
    for (const auto& line : storage::load(filename, 'A')) {
        loaded.push_back(line);
    }
    std::swap(data_, loaded.data_);
    std::swap(sz_, loaded.sz_);
    std::swap(capacity_, loaded.capacity_);
}
