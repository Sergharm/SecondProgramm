#pragma once
#include <cstddef>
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
    bool remove(const std::string& value);  // удаляет первое совпадение
    bool find(const std::string& value) const;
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
    Node* head_;
    Node* tail_;
    std::size_t sz_;
};
