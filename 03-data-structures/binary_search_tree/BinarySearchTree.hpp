#ifndef CPP_ADT_DATA_STRUCTURES_BINARY_SEARCH_TREE_HPP
#define CPP_ADT_DATA_STRUCTURES_BINARY_SEARCH_TREE_HPP

#include <cstddef>
#include <functional>
#include <utility>
#include <vector>

namespace cppadt {

// Unbalanced binary search tree: for every node, all keys in the left subtree compare
// "before" it and all keys in the right subtree compare "after" it. Duplicates are
// rejected. In-order traversal yields the keys in sorted order.
template <typename T, typename Compare = std::less<T>>
class BinarySearchTree {
  struct Node {
    T value;
    Node* left = nullptr;
    Node* right = nullptr;
    explicit Node(const T& v) : value(v) {}
    explicit Node(T&& v) : value(std::move(v)) {}
  };

 public:
  BinarySearchTree() = default;
  explicit BinarySearchTree(Compare cmp) : cmp_(std::move(cmp)) {}

  BinarySearchTree(const BinarySearchTree& other)
      : root_(clone(other.root_)), size_(other.size_), cmp_(other.cmp_) {}

  BinarySearchTree(BinarySearchTree&& other) noexcept
      : root_(other.root_), size_(other.size_), cmp_(std::move(other.cmp_)) {
    other.root_ = nullptr;
    other.size_ = 0;
  }

  BinarySearchTree& operator=(const BinarySearchTree& other) {
    if (this != &other) {
      BinarySearchTree copy(other);
      swap(copy);
    }
    return *this;
  }

  BinarySearchTree& operator=(BinarySearchTree&& other) noexcept {
    if (this != &other) {
      clear();
      root_ = other.root_;
      size_ = other.size_;
      cmp_ = std::move(other.cmp_);
      other.root_ = nullptr;
      other.size_ = 0;
    }
    return *this;
  }

  ~BinarySearchTree() { clear(); }

  bool empty() const noexcept { return size_ == 0; }
  std::size_t size() const noexcept { return size_; }

  // Returns false if the value already exists.
  bool insert(const T& value) {
    Node** slot = &root_;
    while (*slot != nullptr) {
      if (cmp_(value, (*slot)->value)) {
        slot = &(*slot)->left;
      } else if (cmp_((*slot)->value, value)) {
        slot = &(*slot)->right;
      } else {
        return false;  // duplicate
      }
    }
    *slot = new Node(value);
    ++size_;
    return true;
  }

  bool contains(const T& value) const {
    Node* cur = root_;
    while (cur != nullptr) {
      if (cmp_(value, cur->value)) {
        cur = cur->left;
      } else if (cmp_(cur->value, value)) {
        cur = cur->right;
      } else {
        return true;
      }
    }
    return false;
  }

  bool erase(const T& value) {
    Node** slot = &root_;
    while (*slot != nullptr) {
      if (cmp_(value, (*slot)->value)) {
        slot = &(*slot)->left;
      } else if (cmp_((*slot)->value, value)) {
        slot = &(*slot)->right;
      } else {
        erase_node(slot);
        --size_;
        return true;
      }
    }
    return false;
  }

  std::vector<T> in_order() const {
    std::vector<T> out;
    in_order_impl(root_, out);
    return out;
  }

  const T& min() const {
    Node* cur = root_;
    while (cur->left != nullptr) cur = cur->left;
    return cur->value;
  }
  const T& max() const {
    Node* cur = root_;
    while (cur->right != nullptr) cur = cur->right;
    return cur->value;
  }

  void clear() noexcept {
    destroy(root_);
    root_ = nullptr;
    size_ = 0;
  }

  void swap(BinarySearchTree& other) noexcept {
    std::swap(root_, other.root_);
    std::swap(size_, other.size_);
    std::swap(cmp_, other.cmp_);
  }

 private:
  static void destroy(Node* node) noexcept {
    if (node == nullptr) return;
    destroy(node->left);
    destroy(node->right);
    delete node;
  }

  static Node* clone(Node* node) {
    if (node == nullptr) return nullptr;
    Node* copy = new Node(node->value);
    copy->left = clone(node->left);
    copy->right = clone(node->right);
    return copy;
  }

  static void in_order_impl(Node* node, std::vector<T>& out) {
    if (node == nullptr) return;
    in_order_impl(node->left, out);
    out.push_back(node->value);
    in_order_impl(node->right, out);
  }

  // Remove the node referenced by *slot, repairing the tree.
  void erase_node(Node** slot) {
    Node* node = *slot;
    if (node->left == nullptr) {
      *slot = node->right;  // 0 or 1 (right) child
      delete node;
    } else if (node->right == nullptr) {
      *slot = node->left;  // 1 (left) child
      delete node;
    } else {
      // Two children: replace with the in-order successor (min of right subtree).
      Node** succ = &node->right;
      while ((*succ)->left != nullptr) succ = &(*succ)->left;
      Node* successor = *succ;
      node->value = std::move(successor->value);
      *succ = successor->right;  // successor has no left child
      delete successor;
    }
  }

  Node* root_ = nullptr;
  std::size_t size_ = 0;
  Compare cmp_{};
};

}  // namespace cppadt

#endif  // CPP_ADT_DATA_STRUCTURES_BINARY_SEARCH_TREE_HPP
