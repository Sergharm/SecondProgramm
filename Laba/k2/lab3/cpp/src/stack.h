#pragma once
#include <cstddef>
#include <string>
#include <vector>

// Стек фиксированной ёмкости на связном списке.
class Stack {
public:
    explicit Stack(std::size_t cap = 16) : cap_(cap) {}
    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;
    ~Stack();

    void push(const std::string& value);  // std::overflow_error при переполнении
    std::string pop();                    // std::underflow_error, если пуст
    const std::string& top() const;       // std::underflow_error, если пуст
    bool empty() const { return sz_ == 0; }
    std::size_t size() const { return sz_; }
    std::size_t capacity() const { return cap_; }

    std::vector<std::string> items() const;  // от вершины к дну
    std::string toString() const;
    void save(const std::string& filename) const;
    void load(const std::string& filename);

private:
    struct Node {
        std::string value;
        Node* next;
    };
    Node* head_ = nullptr;
    std::size_t sz_ = 0;
    std::size_t cap_;
};
