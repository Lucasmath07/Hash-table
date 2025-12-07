#include <iostream>
#include <map>
#include "../include/hashtable.hpp"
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
    ++reference_word_map[w];
  }
  // Insert the same elements in the hash map.
  for (const auto& [key, value] : reference_word_map) {
    test_word_map.insert(key, value);
  }
  // They should have the same number of information.
  if (reference_word_map.size() != test_word_map.size()) {
    return 1;
  }
  // Create a copy with the copy constructor we want to test.
  ac::HashTable<std::string, size_t> clone(test_word_map);
  // The clone should also have the same number of information.
  if (reference_word_map.size() != clone.size()) {
    return 1;
  }
  // Now let us test if the clone and the original hash they both have the same elements.
  for (const auto& [word, reference_word_count] : reference_word_map) {
    size_t test_word_count;
    auto found = clone.retrieve(word, test_word_count);
    if (not found) {  // We must find this key.
      return 1;
    }
    // The word count should be the same.
    if (test_word_count != reference_word_count) {
      return 1;
    }
  }
  std::cout << "All ok.\n";
  return 0;
}
