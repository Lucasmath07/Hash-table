#include <iostream>
#include <map>
#include "../include/hashtable.hpp"

/// Empty hash table.
/*!
 * Dependencies:
 * @see
 */
int main() {
  // Count the number of occurrences of each word.
  std::map<std::string, size_t> reference_word_map;
  ac::HashTable<std::string, size_t> test_word_map;
  for (const auto& w : { "this",
                         "sentence",
                         "is",
                         "not",
                         "a",
                         "sentence",
                         "this",
                         "sentence",
                         "is",
                         "a",
                         "hoax" }) {
    ++test_word_map[w];
    ++reference_word_map[w];
  }

  // Modify hash table via at()
  for (const auto& [target_key, expected_value] : reference_word_map) {
    test_word_map.at(target_key) *= 10;
  }
  // Get key/value from std dictionary and compare with our hash table.
  // They should yield the same key-value par.
  for (const auto& [target_key, expected_value] : reference_word_map) {
    if (expected_value * 10 != test_word_map.at(target_key)) {
      return 1;
    }
  }
  std::cout << "All ok.\n";
  return 0;
}
