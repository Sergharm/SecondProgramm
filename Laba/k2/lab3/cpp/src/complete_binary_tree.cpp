#include "complete_binary_tree.h"

#include <algorithm>
#include <charconv>
#include <stdexcept>

#include "storage.h"

void CompleteBinaryTree::insert(int key) { keys_.push_back(key); }

bool CompleteBinaryTree::contains(int key) const {
    return std::find(keys_.begin(), keys_.end(), key) != keys_.end();
}

std::vector<int> CompleteBinaryTree::keys(Order order) const {
    if (order == Order::Level) {
        return keys_;
    }
    std::vector<int> result;
    result.reserve(size());
    traverse(0, order, result);
    return result;
}

void CompleteBinaryTree::traverse(std::size_t index, Order order,
                                 std::vector<int>& result) const {
    if (index >= size()) {
        return;
    }
    if (order == Order::Pre) {
        result.push_back(keys_[index]);
    }
    traverse(2 * index + 1, order, result);
    if (order == Order::In) {
        result.push_back(keys_[index]);
    }
    traverse(2 * index + 2, order, result);
    if (order == Order::Post) {
        result.push_back(keys_[index]);
    }
}

std::string CompleteBinaryTree::toString(Order order) const {
    std::string out = "CompleteBinaryTree:";
    for (const int key : keys(order)) {
        out += " " + std::to_string(key);
    }
    return out;
}

void CompleteBinaryTree::save(const std::string& filename) const {
    std::vector<std::string> records;
    records.reserve(size());
    for (const int key : keys_) {
        records.push_back(std::to_string(key));
    }
    storage::save(filename, records, 'T');
}

void CompleteBinaryTree::load(const std::string& filename) {
    std::vector<int> loaded;
    for (const auto& record : storage::load(filename, 'T')) {
        int key = 0;
        const auto end = record.data() + record.size();
        const auto parsed = std::from_chars(record.data(), end, key);
        if (parsed.ec != std::errc{} || parsed.ptr != end) {
            throw std::runtime_error("bad key in complete binary tree file: " + record);
        }
        loaded.push_back(key);
    }
    keys_.swap(loaded);
}
