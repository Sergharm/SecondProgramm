#pragma once
#include <cstddef>
#include <string>
#include <vector>

// Двусвязный список строк.
class DoublyList {
public:
    DoublyList() = default;
    DoublyList(const DoublyList&) = delete;
    DoublyList& operator=(const DoublyList&) = delete;
    ~DoublyList();

    void push_back(const std::string& value);
    void push_front(const std::string& value);
    bool empty() const { return sz_ == 0; }
    std::size_t size() const { return sz_; }
    void clear();

    std::vector<std::string> items() const;
    std::string toString() const;
    void save(const std::string& filename) const;
    void load(const std::string& filename);

private:
    struct Node {
        std::string value;
        Node* prev;
        Node* next;
    };
    Node* head_ = nullptr;
    Node* tail_ = nullptr;
    std::size_t sz_ = 0;
};
