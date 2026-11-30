#include "queue.h"

#include <stdexcept>
#include <utility>

#include "storage.h"
#include "text_io.h"

Queue::~Queue() {
    while (head_) {
        Node* next = head_->next;
        delete head_;
        head_ = next;
    }
}

void Queue::push(const std::string& value) {
    textio::validateValue(value);
    if (sz_ >= cap_) {
        throw std::overflow_error("queue is full");
    }
    auto* node = new Node{value, nullptr};
    if (tail_) {
        tail_->next = node;
    } else {
        head_ = node;
    }
    tail_ = node;
    ++sz_;
}

std::string Queue::pop() {
    if (!head_) {
        throw std::underflow_error("queue is empty");
    }
    Node* node = head_;
    std::string value = std::move(node->value);
    head_ = node->next;
    if (!head_) {
        tail_ = nullptr;
    }
    delete node;
    --sz_;
    return value;
}

const std::string& Queue::front() const {
    if (!head_) {
        throw std::underflow_error("queue is empty");
    }
    return head_->value;
}

std::vector<std::string> Queue::items() const {
    std::vector<std::string> out;
    for (const Node* cur = head_; cur; cur = cur->next) {
        out.push_back(cur->value);
    }
    return out;
}

std::string Queue::toString() const {
    std::string out = "Queue (front -> back): ";
    if (!head_) {
        return out + "empty";
    }
    for (const Node* cur = head_; cur; cur = cur->next) {
        out += (cur == head_ ? "" : " ") + cur->value;
    }
    return out;
}

void Queue::save(const std::string& filename) const { storage::save(filename, items(), 'Q'); }

void Queue::load(const std::string& filename) {
    const auto lines = storage::load(filename, 'Q');
    if (lines.size() > cap_) {
        throw std::overflow_error("file holds more items than capacity");
    }
    Queue loaded(cap_);
    for (const auto& line : lines) {
        loaded.push(line);
    }
    std::swap(head_, loaded.head_);
    std::swap(tail_, loaded.tail_);
    std::swap(sz_, loaded.sz_);
}
