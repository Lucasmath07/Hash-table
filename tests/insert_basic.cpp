#include <iostream>
#include <map>
#include "../include/hashtable.hpp"

/*!
 * Dependencies:
 * @see retrieve(), size()
 */
int main() {
  // Prepare both hash tables with the initialize constructor.
  ac::HashTable<char, int> test_hash_table(3);
  std::map<char, int> reference_hash_table{ { 'x', 27 }, { 'y', 3 }, { 'w', 1 },
                                            { 'a', 21 }, { 'b', 6 }, { 'c', 11 } };
  // We have an empty hash table clone.
  if (not test_hash_table.empty()) {
    return 1;
  }
  // Populate hash table with insert().
  for (const auto& [key, value] : reference_hash_table) {
    auto worked = test_hash_table.insert(key, value);
    if (not worked) {  // We must NOT find this key.
      return 1;
    }
  }
  // Make sure they have the same elements with the same information.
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
