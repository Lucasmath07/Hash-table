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
  std::map<char, int> reference_hash_table{ { 'x', 27 }, { 'y', 3 }, { 'w', 1 },
                                            { 'a', 21 }, { 'b', 6 }, { 'c', 11 } };
  // Make sure they are different
  for (const auto& [key, reference_value] : reference_hash_table) {
    int retrieved_value;
    auto found = test_hash_table.retrieve(key, retrieved_value);
    if (not found) {  // We must NOT find this key.
      return 1;
    }
    // The stored values should be different.
    if (retrieved_value == reference_value) {
      return 1;
    }
  }
  // Let us use the insert() to change the data stored in the table.
  for (const auto& [key, value] : reference_hash_table) {
    int retrieved_value;
    auto found = test_hash_table.retrieve(key, retrieved_value);
    if (not found) {  // We must find this key.
      return 1;
    }
    auto new_insertion = test_hash_table.insert(key, value);
    if (new_insertion) {  // We must NOT find this key.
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
    auto new_insertion = test_hash_table.insert(key, reference_value);
    // The pair <key,value> is not new, they've already been inserted.
    if (new_insertion) {  // This is not a new insertion.
      return 1;
    }
  }
  // Finally, make sure they have the same elements with the same information.
  for (const auto& [key, reference_value] : reference_hash_table) {
    int retrieved_value;
    auto found = test_hash_table.retrieve(key, retrieved_value);
    if (not found) {  // We must find this key.
      return 1;
    }
    // The values should be the same.
    if (retrieved_value != reference_value) {
      return 1;
    }
  }
  std::cout << "All ok.\n";
  return 0;
}
