#include "forward_list.h"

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
    textio::validateValue(value);
    auto* node = new Node{value, nullptr};
    if (tail_) {
        tail_->next = node;
    } else {
        head_ = node;
    }
    tail_ = node;
    ++sz_;
}

void ForwardList::push_front(const std::string& value) {
    textio::validateValue(value);
    head_ = new Node{value, head_};
    if (!tail_) {
        tail_ = head_;
    }
    ++sz_;
}

bool ForwardList::remove(const std::string& value) {
    Node* prev = nullptr;
    for (Node* cur = head_; cur; prev = cur, cur = cur->next) {
        if (cur->value == value) {
            if (prev) {
                prev->next = cur->next;
            } else {
                head_ = cur->next;
            }
            if (cur == tail_) {
                tail_ = prev;
            }
            delete cur;
            --sz_;
            return true;
        }
    }
    return false;
}

bool ForwardList::find(const std::string& value) const {
    for (const Node* cur = head_; cur; cur = cur->next) {
        if (cur->value == value) {
            return true;
        }
    }
    return false;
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
