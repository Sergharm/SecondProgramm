#pragma once
#include <cstddef>
#include <string>
#include <vector>

// Очередь фиксированной ёмкости на связном списке.
class Queue {
public:
    explicit Queue(std::size_t cap = 16) : cap_(cap) {}
    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;
    ~Queue();

    void push(const std::string& value);  // std::overflow_error при переполнении
    std::string pop();                    // std::underflow_error, если пуста
    const std::string& front() const;     // std::underflow_error, если пуста
    bool empty() const { return sz_ == 0; }
    std::size_t size() const { return sz_; }
    std::size_t capacity() const { return cap_; }

    std::vector<std::string> items() const;  // от головы к хвосту
    std::string toString() const;
    void save(const std::string& filename) const;
    void load(const std::string& filename);

private:
    struct Node {
        std::string value;
        Node* next;
    };
    Node* head_ = nullptr;
    Node* tail_ = nullptr;
    std::size_t sz_ = 0;
    std::size_t cap_;
};
