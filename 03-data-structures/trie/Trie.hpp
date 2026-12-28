#ifndef CPP_ADT_DATA_STRUCTURES_TRIE_HPP
#define CPP_ADT_DATA_STRUCTURES_TRIE_HPP

#include <cstddef>
#include <memory>
#include <string>
#include <unordered_map>

namespace cppadt {

// Prefix tree (trie) over strings. Each edge is labelled with a character; a path from
// the root spells a prefix, and nodes flagged is_end mark complete words. Child nodes
// are owned via unique_ptr, so the whole tree frees automatically.
class Trie {
  struct Node {
    std::unordered_map<char, std::unique_ptr<Node>> children;
    bool is_end = false;
  };

 public:
  Trie() : root_(std::make_unique<Node>()) {}

  std::size_t size() const noexcept { return size_; }

  void insert(const std::string& word) {
    Node* cur = root_.get();
    for (char c : word) {
      std::unique_ptr<Node>& child = cur->children[c];
      if (!child) child = std::make_unique<Node>();
      cur = child.get();
    }
    if (!cur->is_end) {
      cur->is_end = true;
      ++size_;
    }
  }

  bool contains(const std::string& word) const {
    const Node* node = find_node(word);
    return node != nullptr && node->is_end;
  }

  bool starts_with(const std::string& prefix) const {
    return find_node(prefix) != nullptr;
  }

 private:
  const Node* find_node(const std::string& text) const {
    const Node* cur = root_.get();
    for (char c : text) {
      auto it = cur->children.find(c);
      if (it == cur->children.end()) return nullptr;
      cur = it->second.get();
    }
    return cur;
  }

  std::unique_ptr<Node> root_;
  std::size_t size_ = 0;
};

}  // namespace cppadt

#endif  // CPP_ADT_DATA_STRUCTURES_TRIE_HPP
