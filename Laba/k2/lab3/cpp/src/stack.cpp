#include "stack.h"

#include <stdexcept>
#include <utility>

#include "storage.h"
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

void Stack::save(const std::string& filename) const { storage::save(filename, items(), 'K'); }

void Stack::load(const std::string& filename) {
    const auto lines = storage::load(filename, 'K');
    if (lines.size() > cap_) {
        throw std::overflow_error("file holds more items than capacity");
    }
    Stack loaded(cap_);
    // Первая запись — вершина. Восстанавливаем стек со дна.
    for (auto it = lines.rbegin(); it != lines.rend(); ++it) {
        loaded.push(*it);
    }
    std::swap(head_, loaded.head_);
    std::swap(sz_, loaded.sz_);
}
