#include <iostream>
#include <map>
#include "../include/hashtable.hpp"

/*!
 * Dependencies:
 * @see retrieve(), size()
 */
int main() {
  // Prepare both hash tables with the initialize constructor.
  std::map<char, int> reference_hash_table{ { 'a', 27 }, { 'b', 3 }, { 'c', 1 } };
  ac::HashTable<char, int> test_hash_table{ { 'a', 27 }, { 'b', 3 }, { 'c', 1 } };
  ac::HashTable<char, int> clone_hash_table;
  // We have an empty hash table clone.
  if (not clone_hash_table.empty()) {
    return 1;
  }
  // Assign here.
  clone_hash_table = test_hash_table;
  // Destroy orginal table, to prove they dont share memory
  test_hash_table.clear();
  // Make sure they have the same elements with the same information.
  for (const auto& [key, reference_value] : reference_hash_table) {
    int retrieved_value;
    auto found = clone_hash_table.retrieve(key, retrieved_value);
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
