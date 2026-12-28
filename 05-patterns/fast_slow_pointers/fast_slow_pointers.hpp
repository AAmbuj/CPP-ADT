#ifndef CPP_ADT_PATTERNS_FAST_SLOW_POINTERS_HPP
#define CPP_ADT_PATTERNS_FAST_SLOW_POINTERS_HPP

namespace cppadt::patterns {

struct ListNode {
  int val;
  ListNode* next = nullptr;
  explicit ListNode(int v, ListNode* n = nullptr) : val(v), next(n) {}
};

// Detect whether a linked list contains a cycle. O(n) time, O(1) space.
inline bool has_cycle(ListNode* head) {
  ListNode *slow = head, *fast = head;
  while (fast && fast->next) {
    slow = slow->next;
    fast = fast->next->next;
    if (slow == fast) return true;
  }
  return false;
}

// Return the entry node of the cycle, or nullptr if there is none.
inline ListNode* cycle_start(ListNode* head) {
  ListNode *slow = head, *fast = head;
  while (fast && fast->next) {
    slow = slow->next;
    fast = fast->next->next;
    if (slow == fast) {
      // Reset slow to head; meeting point is the cycle entry.
      slow = head;
      while (slow != fast) { slow = slow->next; fast = fast->next; }
      return slow;
    }
  }
  return nullptr;
}

// Return the middle node. For even-length lists, returns the second middle.
inline ListNode* middle_node(ListNode* head) {
  ListNode *slow = head, *fast = head;
  while (fast && fast->next) {
    slow = slow->next;
    fast = fast->next->next;
  }
  return slow;
}

// Check whether a linked list is a palindrome. Reverses the second half
// in place, checks, then restores — O(n) time, O(1) extra space.
inline bool is_palindrome(ListNode* head) {
  if (!head || !head->next) return true;
  ListNode *slow = head, *fast = head;
  while (fast->next && fast->next->next) {
    slow = slow->next;
    fast = fast->next->next;
  }
  // Reverse from slow->next onward.
  ListNode* prev = nullptr;
  ListNode* cur = slow->next;
  while (cur) {
    ListNode* nxt = cur->next;
    cur->next = prev;
    prev = cur;
    cur = nxt;
  }
  // Compare first half and reversed second half.
  ListNode* p1 = head;
  ListNode* p2 = prev;
  bool ok = true;
  while (p2 && ok) {
    if (p1->val != p2->val) ok = false;
    p1 = p1->next;
    p2 = p2->next;
  }
  // Restore the second half.
  cur = prev;
  prev = nullptr;
  while (cur) {
    ListNode* nxt = cur->next;
    cur->next = prev;
    prev = cur;
    cur = nxt;
  }
  slow->next = prev;
  return ok;
}

}  // namespace cppadt::patterns
#endif  // CPP_ADT_PATTERNS_FAST_SLOW_POINTERS_HPP
