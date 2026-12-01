#include "int_bst.hpp"
#include <algorithm>
#include <stdexcept>

IntBST::~IntBST() { destroy(root_); }
void IntBST::destroy(Node* node) noexcept {
    if (!node) return;
    destroy(node->left);
    destroy(node->right);
    delete node;
}

bool IntBST::contains(int key) const {
    const Node* cur = root_;
    while (cur) {
        if (key < cur->key) cur = cur->left;
        else if (key > cur->key) cur = cur->right;
        else return true;
    }
    return false;
}

bool IntBST::insert(int key) { return insert_at(root_, key); }
bool IntBST::insert_at(Node*& node, int key) {
    if (!node) {
        node = new Node{key};
        ++size_;
        return true;
    }
    if (key < node->key) return insert_at(node->left, key);
    if (key > node->key) return insert_at(node->right, key);
    return false;
}

bool IntBST::erase(int key) { return erase_at(root_, key); }
bool IntBST::erase_at(Node*& node, int key) {
    if (!node) return false;
    if (key < node->key) return erase_at(node->left, key);
    if (key > node->key) return erase_at(node->right, key);

    if (node->left && node->right) {
        Node* succ = node->right;
        while (succ->left) succ = succ->left;
        node->key = succ->key;
        return erase_at(node->right, succ->key);
    }

    Node* victim = node;
    node = node->left ? node->left : node->right;
    delete victim;
    --size_;
    return true;
}

std::vector<int> IntBST::inorder() const {
    std::vector<int> result;
    result.reserve(size_);
    inorder_at(root_, result);
    return result;
}
void IntBST::inorder_at(const Node* node, std::vector<int>& out) {
    if (!node) return;
    inorder_at(node->left, out);
    out.push_back(node->key);
    inorder_at(node->right, out);
}

int IntBST::height() const noexcept { return height_at(root_); }
int IntBST::height_at(const Node* node) noexcept {
    if (!node) return 0;
    return 1 + std::max(height_at(node->left), height_at(node->right));
}

bool IntBST::check_invariant() const {
    std::size_t count = 0;
    return validate(root_, std::nullopt, std::nullopt, count) && count == size_;
}
bool IntBST::validate(const Node* node, std::optional<int> lower,
                      std::optional<int> upper, std::size_t& count) {
    if (!node) return true;
    if (lower && node->key <= *lower) return false;
    if (upper && node->key >= *upper) return false;
    ++count;
    return validate(node->left, lower, node->key, count) &&
           validate(node->right, node->key, upper, count);
}
