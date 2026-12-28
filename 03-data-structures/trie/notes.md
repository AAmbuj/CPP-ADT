# Trie (Prefix Tree)

A **trie** stores strings by sharing common prefixes along tree edges. Each node
represents a prefix; a boolean `is_end` marks where a complete word ends. See
[Trie.hpp](Trie.hpp). Children are held in a `unordered_map<char, unique_ptr<Node>>`, so
the tree frees itself automatically (no manual `delete`).

## Complexity (L = key length)
| Operation      | Time | Notes                                   |
|----------------|------|-----------------------------------------|
| `insert`       | O(L) | independent of how many words are stored|
| `contains`     | O(L) | exact word (needs `is_end`)             |
| `starts_with`  | O(L) | any word with this prefix               |

Space is `O(total characters)` in the worst case, but shared prefixes save memory. A
fixed alphabet (e.g. lowercase a–z) can use a 26-slot array per node for speed instead of
a hash map.

## Why a trie over a hash set?
A hash set answers "is this exact word present?" in O(L) too, but a trie also answers
**prefix** questions (`starts_with`, autocomplete, longest-prefix match) and can enumerate
words in sorted order — things hashing can't do directly.

## Interview talking points
- Implement **autocomplete** / typeahead and spell-checkers.
- Word Search II (trie + DFS on a grid); replace-words; longest common prefix.
- **Maximum XOR of two numbers** using a binary trie of bits.
- IP routing / longest-prefix match.

## Self-check
- [ ] I can implement insert / contains / starts_with from memory.
- [ ] I can explain the array-vs-map child representation trade-off.
- [ ] I can use a trie for autocomplete and for max-XOR.
