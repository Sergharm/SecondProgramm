#pragma once
#include <cstddef>
#include <optional>
#include <string>
#include <vector>

// Односвязный список строк.
class ForwardList {
public:
    ForwardList();
    ForwardList(const ForwardList& other);
    ForwardList& operator=(const ForwardList& other);
    ~ForwardList();

    void push_back(const std::string& value);
    void push_front(const std::string& value);
    bool insert_before(const std::string& target, const std::string& value);
    bool insert_after(const std::string& target, const std::string& value);
    std::string pop_front();
    std::string pop_back();
    bool remove_before(const std::string& target);
    bool remove_after(const std::string& target);
    bool remove(const std::string& value);  // удаляет первое совпадение
    bool find(const std::string& value) const;
    std::optional<std::size_t> index_of(const std::string& value) const;
    const std::string& front() const;
    const std::string& back() const;
    const std::string& at(std::size_t index) const;
    std::size_t size() const { return sz_; }
    bool empty() const { return sz_ == 0; }
    void clear();

    std::vector<std::string> items() const;
    std::string toString() const;
    void save(const std::string& filename) const;
    void load(const std::string& filename);

private:
    struct Node {
        std::string value;
        Node* next;
    };
    struct Position {
        Node* previous;
        Node* node;
        std::size_t index;
    };
    Position locate(const std::string& value) const;
    Node* previous_of(const Node* node) const;
    void insert_after_node(Node* previous, const std::string& value);
    std::string erase_after_node(Node* previous);

    Node* head_;
    Node* tail_;
    std::size_t sz_;
};
