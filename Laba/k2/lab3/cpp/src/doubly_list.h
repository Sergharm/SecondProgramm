#pragma once
#include <cstddef>
#include <optional>
#include <string>
#include <utility>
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
    bool insert_before(const std::string& target, const std::string& value);
    bool insert_after(const std::string& target, const std::string& value);
    std::string pop_front();
    std::string pop_back();
    bool remove_before(const std::string& target);
    bool remove_after(const std::string& target);
    bool remove(const std::string& value);
    bool find(const std::string& value) const;
    std::optional<std::size_t> index_of(const std::string& value) const;
    const std::string& front() const;
    const std::string& back() const;
    const std::string& at(std::size_t index) const;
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
    std::pair<Node*, std::size_t> locate(const std::string& value) const;
    void insert_between(Node* previous, Node* next, const std::string& value);
    std::string erase(Node* node);

    Node* head_ = nullptr;
    Node* tail_ = nullptr;
    std::size_t sz_ = 0;
};
