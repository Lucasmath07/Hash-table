#include <iostream>
#include <map>
#include "../include/hashtable.hpp"

/*!
 * Dependencies:
 * @see retrieve(), size()
 */
int main() {
  // Prepare both hash tables with the initialize constructor.
  ac::HashTable<char, int> test_hash_table{ { 'x', 27 }, { 'y', 3 }, { 'w', 1 } };
  std::map<char, int> reference_hash_table{ { 'a', 27 }, { 'b', 3 }, { 'c', 1 } };
  // Make sure they are different
  for (const auto& [key, reference_value] : reference_hash_table) {
    int retrieved_value;
    auto found = test_hash_table.retrieve(key, retrieved_value);
    if (found) {  // We must NOT find this key.
      return 1;
    }
  }
  // Testing initializer assignment
  test_hash_table = { { 'a', 27 }, { 'b', 3 }, { 'c', 1 } };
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
