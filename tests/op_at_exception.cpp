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
    bool worked{ false };
    try {
      // This should fail, because there is no key in the hash.
      ++test_word_map.at(w);
    } catch (const std::out_of_range& e) {
      worked = true;
    }
    if (not worked) {
      return 1;
    }
  }
  std::cout << "All ok.\n";
  return 0;
}
