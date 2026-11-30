#pragma once
#include <cstddef>
#include <string>
#include <vector>

// АВЛ-дерево целых ключей (дубликаты игнорируются).
class AVLTree {
public:
    AVLTree() = default;
    AVLTree(const AVLTree&) = delete;
    AVLTree& operator=(const AVLTree&) = delete;
    ~AVLTree();

    void insert(int key);
    bool contains(int key) const;
    bool remove(int key);
    bool is_balanced() const;
    std::size_t size() const { return sz_; }
    int height() const { return getHeight(root_); }
    bool empty() const { return sz_ == 0; }
    void clear();

    std::vector<int> keys() const;  // in-order
    std::string toString() const;
    void save(const std::string& filename) const;
    void load(const std::string& filename);

private:
    struct Node {
        int key;
        int height;
        Node* left;
        Node* right;
    };

    static int getHeight(const Node* node);
    static int balanceFactor(const Node* node);
    static void updateHeight(Node* node);
    static Node* rotateRight(Node* y);
    static Node* rotateLeft(Node* x);
    static Node* balance(Node* node);
    static Node* insertNode(Node* node, int key, bool& inserted);
    static Node* removeNode(Node* node, int key, bool& removed);
    static int checkedHeight(const Node* node);
    static void destroy(Node* node);
    static void collect(const Node* node, std::vector<int>& out);

    Node* root_ = nullptr;
    std::size_t sz_ = 0;
};
