#include "avl_tree.h"

#include <algorithm>
#include <stdexcept>
#include <utility>

#include "storage.h"

AVLTree::~AVLTree() { destroy(root_); }

void AVLTree::clear() {
    destroy(root_);
    root_ = nullptr;
    sz_ = 0;
}

void AVLTree::destroy(Node* node) {
    if (!node) {
        return;
    }
    destroy(node->left);
    destroy(node->right);
    delete node;
}

int AVLTree::getHeight(const Node* node) { return node ? node->height : 0; }

int AVLTree::balanceFactor(const Node* node) {
    return node ? getHeight(node->left) - getHeight(node->right) : 0;
}

void AVLTree::updateHeight(Node* node) {
    node->height = 1 + std::max(getHeight(node->left), getHeight(node->right));
}

AVLTree::Node* AVLTree::rotateRight(Node* y) {
    Node* x = y->left;
    y->left = x->right;
    x->right = y;
    updateHeight(y);
    updateHeight(x);
    return x;
}

AVLTree::Node* AVLTree::rotateLeft(Node* x) {
    Node* y = x->right;
    x->right = y->left;
    y->left = x;
    updateHeight(x);
    updateHeight(y);
    return y;
}

AVLTree::Node* AVLTree::balance(Node* node) {
    const int bf = balanceFactor(node);
    if (bf > 1) {
        if (balanceFactor(node->left) < 0) {
            node->left = rotateLeft(node->left);
        }
        return rotateRight(node);
    }
    if (bf < -1) {
        if (balanceFactor(node->right) > 0) {
            node->right = rotateRight(node->right);
        }
        return rotateLeft(node);
    }
    return node;
}

AVLTree::Node* AVLTree::insertNode(Node* node, int key, bool& inserted) {
    if (!node) {
        inserted = true;
        return new Node{key, 1, nullptr, nullptr};
    }
    if (key < node->key) {
        node->left = insertNode(node->left, key, inserted);
    } else if (key > node->key) {
        node->right = insertNode(node->right, key, inserted);
    } else {
        return node;  // дубликат
    }
    updateHeight(node);
    return balance(node);
}

void AVLTree::insert(int key) {
    bool inserted = false;
    root_ = insertNode(root_, key, inserted);
    if (inserted) {
        ++sz_;
    }
}

bool AVLTree::contains(int key) const {
    const Node* cur = root_;
    while (cur) {
        if (key == cur->key) {
            return true;
        }
        cur = key < cur->key ? cur->left : cur->right;
    }
    return false;
}

AVLTree::Node* AVLTree::removeNode(Node* node, int key, bool& removed) {
    if (!node) {
        return nullptr;
    }
    if (key < node->key) {
        node->left = removeNode(node->left, key, removed);
    } else if (key > node->key) {
        node->right = removeNode(node->right, key, removed);
    } else {
        removed = true;
        if (!node->left || !node->right) {
            Node* child = node->left ? node->left : node->right;
            delete node;
            return child;
        }
        const Node* successor = node->right;
        while (successor->left) {
            successor = successor->left;
        }
        node->key = successor->key;
        node->right = removeNode(node->right, node->key, removed);
    }
    updateHeight(node);
    return balance(node);
}

bool AVLTree::remove(int key) {
    bool removed = false;
    root_ = removeNode(root_, key, removed);
    if (removed) {
        --sz_;
    }
    return removed;
}

int AVLTree::checkedHeight(const Node* node) {
    if (!node) {
        return 0;
    }
    const int left = checkedHeight(node->left);
    const int right = checkedHeight(node->right);
    if (left < 0 || right < 0 || left > right + 1 || right > left + 1) {
        return -1;
    }
    const int expected = 1 + std::max(left, right);
    return node->height == expected ? expected : -1;
}

bool AVLTree::is_balanced() const { return checkedHeight(root_) >= 0; }

void AVLTree::collect(const Node* node, std::vector<int>& out) {
    if (!node) {
        return;
    }
    collect(node->left, out);
    out.push_back(node->key);
    collect(node->right, out);
}

std::vector<int> AVLTree::keys() const {
    std::vector<int> out;
    out.reserve(sz_);
    collect(root_, out);
    return out;
}

std::string AVLTree::toString() const {
    std::string out = "AVLTree (in-order):";
    for (int k : keys()) {
        out += " " + std::to_string(k);
    }
    return out;
}

void AVLTree::save(const std::string& filename) const {
    std::vector<std::string> lines;
    for (int k : keys()) {
        lines.push_back(std::to_string(k));
    }
    storage::save(filename, lines, 'V');
}

void AVLTree::load(const std::string& filename) {
    AVLTree loaded;
    for (const auto& line : storage::load(filename, 'V')) {
        std::size_t pos = 0;
        int key = 0;
        try {
            key = std::stoi(line, &pos);
        } catch (const std::exception&) {
            throw std::runtime_error("bad key in AVL file: " + line);
        }
        if (pos != line.size()) {
            throw std::runtime_error("bad key in AVL file: " + line);
        }
        loaded.insert(key);
    }
    std::swap(root_, loaded.root_);
    std::swap(sz_, loaded.sz_);
}
