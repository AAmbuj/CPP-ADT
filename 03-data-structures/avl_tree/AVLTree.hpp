#ifndef CPP_ADT_DATA_STRUCTURES_AVL_TREE_HPP
#define CPP_ADT_DATA_STRUCTURES_AVL_TREE_HPP

#include <algorithm>
#include <cstddef>
#include <functional>
#include <utility>
#include <vector>

namespace cppadt {

// Self-balancing binary search tree. After every insert/erase, rotations restore the AVL
// invariant: at every node the heights of the two subtrees differ by at most 1, keeping
// the height O(log n) and all operations O(log n) even for sorted input.
template <typename T, typename Compare = std::less<T>>
class AVLTree {
  struct Node {
    T value;
    Node* left = nullptr;
    Node* right = nullptr;
    int height = 1;
    explicit Node(const T& v) : value(v) {}
  };

 public:
  AVLTree() = default;
  explicit AVLTree(Compare cmp) : cmp_(std::move(cmp)) {}

  AVLTree(const AVLTree& other)
      : root_(clone(other.root_)), size_(other.size_), cmp_(other.cmp_) {}

  AVLTree(AVLTree&& other) noexcept
      : root_(other.root_), size_(other.size_), cmp_(std::move(other.cmp_)) {
    other.root_ = nullptr;
    other.size_ = 0;
  }

  AVLTree& operator=(const AVLTree& other) {
    if (this != &other) {
      AVLTree copy(other);
      swap(copy);
    }
    return *this;
  }

  AVLTree& operator=(AVLTree&& other) noexcept {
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

  ~AVLTree() { clear(); }

  bool empty() const noexcept { return size_ == 0; }
  std::size_t size() const noexcept { return size_; }
  int height() const { return height_of(root_); }

  bool insert(const T& value) {
    bool inserted = false;
    root_ = insert_impl(root_, value, inserted);
    if (inserted) ++size_;
    return inserted;
  }

  bool erase(const T& value) {
    bool removed = false;
    root_ = erase_impl(root_, value, removed);
    if (removed) --size_;
    return removed;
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

  std::vector<T> in_order() const {
    std::vector<T> out;
    in_order_impl(root_, out);
    return out;
  }

  // Checks the AVL balance invariant across the whole tree (used by tests).
  bool is_balanced() const { return check_balanced(root_); }

  void clear() noexcept {
    destroy(root_);
    root_ = nullptr;
    size_ = 0;
  }

  void swap(AVLTree& other) noexcept {
    std::swap(root_, other.root_);
    std::swap(size_, other.size_);
    std::swap(cmp_, other.cmp_);
  }

 private:
  static int height_of(Node* n) { return n ? n->height : 0; }
  static int balance_factor(Node* n) {
    return n ? height_of(n->left) - height_of(n->right) : 0;
  }
  static void update_height(Node* n) {
    n->height = 1 + std::max(height_of(n->left), height_of(n->right));
  }

  static Node* rotate_right(Node* y) {
    Node* x = y->left;
    y->left = x->right;
    x->right = y;
    update_height(y);
    update_height(x);
    return x;
  }
  static Node* rotate_left(Node* x) {
    Node* y = x->right;
    x->right = y->left;
    y->left = x;
    update_height(x);
    update_height(y);
    return y;
  }

  static Node* rebalance(Node* n) {
    update_height(n);
    int bf = balance_factor(n);
    if (bf > 1) {  // left-heavy
      if (balance_factor(n->left) < 0) n->left = rotate_left(n->left);  // left-right
      return rotate_right(n);
    }
    if (bf < -1) {  // right-heavy
      if (balance_factor(n->right) > 0) n->right = rotate_right(n->right);  // right-left
      return rotate_left(n);
    }
    return n;
  }

  Node* insert_impl(Node* n, const T& value, bool& inserted) {
    if (n == nullptr) {
      inserted = true;
      return new Node(value);
    }
    if (cmp_(value, n->value)) {
      n->left = insert_impl(n->left, value, inserted);
    } else if (cmp_(n->value, value)) {
      n->right = insert_impl(n->right, value, inserted);
    } else {
      inserted = false;  // duplicate
      return n;
    }
    return rebalance(n);
  }

  static Node* min_node(Node* n) {
    while (n->left != nullptr) n = n->left;
    return n;
  }

  Node* erase_impl(Node* n, const T& value, bool& removed) {
    if (n == nullptr) return nullptr;
    if (cmp_(value, n->value)) {
      n->left = erase_impl(n->left, value, removed);
    } else if (cmp_(n->value, value)) {
      n->right = erase_impl(n->right, value, removed);
    } else {
      removed = true;
      if (n->left == nullptr || n->right == nullptr) {
        Node* child = n->left ? n->left : n->right;
        delete n;
        return child;  // may be nullptr
      }
      Node* successor = min_node(n->right);
      n->value = successor->value;
      bool dummy = false;
      n->right = erase_impl(n->right, successor->value, dummy);
    }
    return rebalance(n);
  }

  static void destroy(Node* n) noexcept {
    if (n == nullptr) return;
    destroy(n->left);
    destroy(n->right);
    delete n;
  }
  static Node* clone(Node* n) {
    if (n == nullptr) return nullptr;
    Node* copy = new Node(n->value);
    copy->height = n->height;
    copy->left = clone(n->left);
    copy->right = clone(n->right);
    return copy;
  }
  static void in_order_impl(Node* n, std::vector<T>& out) {
    if (n == nullptr) return;
    in_order_impl(n->left, out);
    out.push_back(n->value);
    in_order_impl(n->right, out);
  }
  static bool check_balanced(Node* n) {
    if (n == nullptr) return true;
    int bf = balance_factor(n);
    if (bf < -1 || bf > 1) return false;
    return check_balanced(n->left) && check_balanced(n->right);
  }

  Node* root_ = nullptr;
  std::size_t size_ = 0;
  Compare cmp_{};
};

}  // namespace cppadt

#endif  // CPP_ADT_DATA_STRUCTURES_AVL_TREE_HPP
