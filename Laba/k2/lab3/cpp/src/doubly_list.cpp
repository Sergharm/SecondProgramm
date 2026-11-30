#include "doubly_list.h"

#include <utility>

#include "storage.h"
#include "text_io.h"

DoublyList::~DoublyList() { clear(); }

void DoublyList::push_back(const std::string& value) {
    textio::validateValue(value);
    auto* node = new Node{value, tail_, nullptr};
    if (tail_) {
        tail_->next = node;
    } else {
        head_ = node;
    }
    tail_ = node;
    ++sz_;
}

void DoublyList::push_front(const std::string& value) {
    textio::validateValue(value);
    auto* node = new Node{value, nullptr, head_};
    if (head_) {
        head_->prev = node;
    } else {
        tail_ = node;
    }
    head_ = node;
    ++sz_;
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
