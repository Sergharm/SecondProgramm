#include "doubly_list.h"

#include <stdexcept>
#include <utility>

#include "storage.h"
#include "text_io.h"

DoublyList::~DoublyList() { clear(); }

void DoublyList::push_back(const std::string& value) {
    insert_between(tail_, nullptr, value);
}

void DoublyList::push_front(const std::string& value) {
    insert_between(nullptr, head_, value);
}

void DoublyList::insert_between(Node* previous, Node* next, const std::string& value) {
    textio::validateValue(value);
    auto* node = new Node{value, previous, next};
    if (previous) {
        previous->next = node;
    } else {
        head_ = node;
    }
    if (next) {
        next->prev = node;
    } else {
        tail_ = node;
    }
    ++sz_;
}

std::string DoublyList::erase(Node* node) {
    if (node->prev) {
        node->prev->next = node->next;
    } else {
        head_ = node->next;
    }
    if (node->next) {
        node->next->prev = node->prev;
    } else {
        tail_ = node->prev;
    }
    std::string value = std::move(node->value);
    delete node;
    --sz_;
    return value;
}

std::pair<DoublyList::Node*, std::size_t> DoublyList::locate(const std::string& value) const {
    std::size_t index = 0;
    for (Node* node = head_; node; node = node->next, ++index) {
        if (node->value == value) {
            return {node, index};
        }
    }
    return {nullptr, index};
}

bool DoublyList::insert_before(const std::string& target, const std::string& value) {
    Node* node = locate(target).first;
    if (!node) {
        return false;
    }
    insert_between(node->prev, node, value);
    return true;
}

bool DoublyList::insert_after(const std::string& target, const std::string& value) {
    Node* node = locate(target).first;
    if (!node) {
        return false;
    }
    insert_between(node, node->next, value);
    return true;
}

std::string DoublyList::pop_front() {
    if (empty()) {
        throw std::underflow_error("list is empty");
    }
    return erase(head_);
}

std::string DoublyList::pop_back() {
    if (empty()) {
        throw std::underflow_error("list is empty");
    }
    return erase(tail_);
}

bool DoublyList::remove_before(const std::string& target) {
    Node* node = locate(target).first;
    if (!node || !node->prev) {
        return false;
    }
    erase(node->prev);
    return true;
}

bool DoublyList::remove_after(const std::string& target) {
    Node* node = locate(target).first;
    if (!node || !node->next) {
        return false;
    }
    erase(node->next);
    return true;
}

bool DoublyList::remove(const std::string& value) {
    Node* node = locate(value).first;
    if (!node) {
        return false;
    }
    erase(node);
    return true;
}

bool DoublyList::find(const std::string& value) const { return locate(value).first != nullptr; }

std::optional<std::size_t> DoublyList::index_of(const std::string& value) const {
    const auto [node, index] = locate(value);
    if (node) {
        return index;
    }
    return std::nullopt;
}

const std::string& DoublyList::front() const {
    if (empty()) {
        throw std::underflow_error("list is empty");
    }
    return head_->value;
}

const std::string& DoublyList::back() const {
    if (empty()) {
        throw std::underflow_error("list is empty");
    }
    return tail_->value;
}

const std::string& DoublyList::at(std::size_t index) const {
    if (index >= sz_) {
        throw std::out_of_range("list index out of range");
    }
    if (index < sz_ / 2) {
        const Node* current = head_;
        for (std::size_t i = 0; i < index; ++i) {
            current = current->next;
        }
        return current->value;
    }
    const Node* current = tail_;
    for (std::size_t i = sz_ - 1; i > index; --i) {
        current = current->prev;
    }
    return current->value;
}

void DoublyList::clear() {
    while (head_) {
        Node* next = head_->next;
        delete head_;
        head_ = next;
    }
    tail_ = nullptr;
    sz_ = 0;
}

std::vector<std::string> DoublyList::items() const {
    std::vector<std::string> out;
    out.reserve(sz_);
    for (const Node* cur = head_; cur; cur = cur->next) {
        out.push_back(cur->value);
    }
    return out;
}

std::string DoublyList::toString() const {
    std::string out = "List: ";
    if (!head_) {
        return out + "empty";
    }
    for (const Node* cur = head_; cur; cur = cur->next) {
        out += cur->value + " <-> ";
    }
    return out + "nullptr";
}

void DoublyList::save(const std::string& filename) const { storage::save(filename, items(), 'L'); }

void DoublyList::load(const std::string& filename) {
    DoublyList loaded;
    for (const auto& line : storage::load(filename, 'L')) {
        loaded.push_back(line);
    }
    std::swap(head_, loaded.head_);
    std::swap(tail_, loaded.tail_);
    std::swap(sz_, loaded.sz_);
}
