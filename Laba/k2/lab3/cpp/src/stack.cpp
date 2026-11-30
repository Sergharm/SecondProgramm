#include "stack.h"

#include <stdexcept>
#include <utility>

#include "text_io.h"

Stack::~Stack() {
    while (head_) {
        Node* next = head_->next;
        delete head_;
        head_ = next;
    }
}

void Stack::push(const std::string& value) {
    textio::validateValue(value);
    if (sz_ >= cap_) {
        throw std::overflow_error("stack is full");
    }
    head_ = new Node{value, head_};
    ++sz_;
}

std::string Stack::pop() {
    if (!head_) {
        throw std::underflow_error("stack is empty");
    }
    Node* node = head_;
    std::string value = std::move(node->value);
    head_ = node->next;
    delete node;
    --sz_;
    return value;
}

const std::string& Stack::top() const {
    if (!head_) {
        throw std::underflow_error("stack is empty");
    }
    return head_->value;
}

std::vector<std::string> Stack::items() const {
    std::vector<std::string> out;
    for (const Node* cur = head_; cur; cur = cur->next) {
        out.push_back(cur->value);
    }
    return out;
}

std::string Stack::toString() const {
    std::string out = "Stack (top -> bottom): ";
    if (!head_) {
        return out + "empty";
    }
    for (const Node* cur = head_; cur; cur = cur->next) {
        out += (cur == head_ ? "" : " ") + cur->value;
    }
    return out;
}

void Stack::save(const std::string& filename) const { textio::saveLines(filename, items()); }

void Stack::load(const std::string& filename) {
    const auto lines = textio::loadLines(filename);
    if (lines.size() > cap_) {
        throw std::overflow_error("file holds more items than capacity");
    }
    while (!empty()) {
        pop();
    }
    // Первая строка файла — вершина, поэтому кладём с конца.
    for (auto it = lines.rbegin(); it != lines.rend(); ++it) {
        push(*it);
    }
}
