#include <iostream>
#include <map>
#include "../include/hashtable.hpp"

/*!
 * Dependencies:
 * @see retrieve(), size()
 */
int main() {
  // Prepare both hash tables with the initialize constructor.
  ac::HashTable<char, int> test_hash_table{ { 'x', 2 }, { 'y', 1 }, { 'w', 4 },
                                            { 'a', 5 }, { 'b', 8 }, { 'c', 7 } };
  std::map<char, int> reference_hash_table{ { 'x', 2 }, { 'y', 1 }, { 'w', 4 },
                                            { 'a', 5 }, { 'b', 8 }, { 'c', 7 } };
  // Erase each element.
  for (const auto& [key, reference_value] : reference_hash_table) {
    auto found = test_hash_table.erase(key);
    if (not found) {  // We must find this key.
      return 1;
    }
  }
  // Hash table must be empty by now.
  if (not test_hash_table.empty()) {
    return 1;
  }
  // Anyway, let us try to locate the erased elements.
  for (const auto& [key, reference_value] : reference_hash_table) {
    int retrieved_value{ 0 };
    auto found = test_hash_table.retrieve(key, retrieved_value);
    if (found) {  // We must NOT find this key.
      return 1;
    }
    if (retrieved_value != 0) {  // retrieved value should stay the same.
      return 1;
    }
  }
  std::cout << "All ok.\n";
  return 0;
}
