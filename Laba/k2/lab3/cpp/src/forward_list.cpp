#include "forward_list.h"

#include <stdexcept>
#include <utility>

#include "storage.h"
#include "text_io.h"

ForwardList::ForwardList() : head_(nullptr), tail_(nullptr), sz_(0) {}

ForwardList::ForwardList(const ForwardList& other) : ForwardList() {
    for (const auto& v : other.items()) {
        push_back(v);
    }
}

ForwardList& ForwardList::operator=(const ForwardList& other) {
    if (this != &other) {
        ForwardList copy(other);
        std::swap(head_, copy.head_);
        std::swap(tail_, copy.tail_);
        std::swap(sz_, copy.sz_);
    }
    return *this;
}

ForwardList::~ForwardList() { clear(); }

void ForwardList::push_back(const std::string& value) {
    insert_after_node(tail_, value);
}

void ForwardList::push_front(const std::string& value) {
    insert_after_node(nullptr, value);
}

void ForwardList::insert_after_node(Node* previous, const std::string& value) {
    textio::validateValue(value);
    auto* node = new Node{value, nullptr};
    if (previous) {
        node->next = previous->next;
        previous->next = node;
    } else {
        node->next = head_;
        head_ = node;
    }
    if (!node->next) {
        tail_ = node;
    }
    ++sz_;
}

std::string ForwardList::erase_after_node(Node* previous) {
    Node*& next = previous ? previous->next : head_;
    Node* removed = next;
    std::string value = std::move(removed->value);
    next = removed->next;
    if (removed == tail_) {
        tail_ = previous;
    }
    delete removed;
    --sz_;
    return value;
}

ForwardList::Position ForwardList::locate(const std::string& value) const {
    Position position{nullptr, head_, 0};
    while (position.node && position.node->value != value) {
        position.previous = position.node;
        position.node = position.node->next;
        ++position.index;
    }
    return position;
}

ForwardList::Node* ForwardList::previous_of(const Node* node) const {
    Node* previous = nullptr;
    for (Node* current = head_; current != node; current = current->next) {
        previous = current;
    }
    return previous;
}

bool ForwardList::insert_before(const std::string& target, const std::string& value) {
    const auto position = locate(target);
    if (!position.node) {
        return false;
    }
    insert_after_node(position.previous, value);
    return true;
}

bool ForwardList::insert_after(const std::string& target, const std::string& value) {
    const auto position = locate(target);
    if (!position.node) {
        return false;
    }
    insert_after_node(position.node, value);
    return true;
}

std::string ForwardList::pop_front() {
    if (empty()) {
        throw std::underflow_error("list is empty");
    }
    return erase_after_node(nullptr);
}

std::string ForwardList::pop_back() {
    if (empty()) {
        throw std::underflow_error("list is empty");
    }
    return erase_after_node(previous_of(tail_));
}

bool ForwardList::remove_before(const std::string& target) {
    const auto position = locate(target);
    if (!position.node || !position.previous) {
        return false;
    }
    erase_after_node(previous_of(position.previous));
    return true;
}

bool ForwardList::remove_after(const std::string& target) {
    const auto position = locate(target);
    if (!position.node || !position.node->next) {
        return false;
    }
    erase_after_node(position.node);
    return true;
}

bool ForwardList::remove(const std::string& value) {
    const auto position = locate(value);
    if (!position.node) {
        return false;
    }
    erase_after_node(position.previous);
    return true;
}

bool ForwardList::find(const std::string& value) const { return locate(value).node != nullptr; }

std::optional<std::size_t> ForwardList::index_of(const std::string& value) const {
    const auto position = locate(value);
    if (position.node) {
        return position.index;
    }
    return std::nullopt;
}

const std::string& ForwardList::front() const {
    if (empty()) {
        throw std::underflow_error("list is empty");
    }
    return head_->value;
}

const std::string& ForwardList::back() const {
    if (empty()) {
        throw std::underflow_error("list is empty");
    }
    return tail_->value;
}

const std::string& ForwardList::at(std::size_t index) const {
    if (index >= sz_) {
        throw std::out_of_range("list index out of range");
    }
    const Node* current = head_;
    for (std::size_t i = 0; i < index; ++i) {
        current = current->next;
    }
    return current->value;
}

void ForwardList::clear() {
    while (head_) {
        Node* next = head_->next;
        delete head_;
        head_ = next;
    }
    tail_ = nullptr;
    sz_ = 0;
}

std::vector<std::string> ForwardList::items() const {
    std::vector<std::string> out;
    out.reserve(sz_);
    for (const Node* cur = head_; cur; cur = cur->next) {
        out.push_back(cur->value);
    }
    return out;
}

std::string ForwardList::toString() const {
    std::string out = "List: ";
    if (!head_) {
        return out + "empty";
    }
    for (const Node* cur = head_; cur; cur = cur->next) {
        out += cur->value + " -> ";
    }
    return out + "nullptr";
}

void ForwardList::save(const std::string& filename) const { storage::save(filename, items(), 'F'); }

void ForwardList::load(const std::string& filename) {
    ForwardList loaded;
    for (const auto& line : storage::load(filename, 'F')) {
        loaded.push_back(line);
    }
    std::swap(head_, loaded.head_);
    std::swap(tail_, loaded.tail_);
    std::swap(sz_, loaded.sz_);
}
