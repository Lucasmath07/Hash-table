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
  std::map<char, int> unexpected{ { 's', 27 }, { 'e', 3 }, { 'g', 1 },
                                  { 'q', 21 }, { 'i', 6 }, { 'j', 11 } };
  auto current_size = test_hash_table.size();
  // Try to erase non-existing keys
  for (const auto& [key, reference_value] : unexpected) {
    auto found = test_hash_table.erase(key);
    if (found) {  // We must NOT find this key.
      return 1;
    }
  }
  // Size must be the same as before.
  if (test_hash_table.size() != current_size) {
    return 1;
  }

  // Make sure tha hash table has not changed.
  for (const auto& [key, reference_value] : reference_hash_table) {
    int retrieved_value;
    auto found = test_hash_table.retrieve(key, retrieved_value);
    if (not found) {  // We must find this key.
      return 1;
    }
    // The int value should be the same.
    if (retrieved_value != reference_value) {
      return 1;
    }
  }
  std::cout << "All ok.\n";
  return 0;
}
