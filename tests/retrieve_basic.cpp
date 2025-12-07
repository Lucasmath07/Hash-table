#include <iostream>
#include <map>
#include "../include/hashtable.hpp"

/*!
 * Dependencies:
 * @see retrieve(), size()
 */
int main() {
  // Prepare both hash tables with the initialize constructor.
  ac::HashTable<char, int> test_hash_table{ { 'x', 27 }, { 'y', 3 }, { 'w', 1 },
                                            { 'a', 21 }, { 'b', 6 }, { 'c', 11 } };
  std::map<char, int> reference_hash_table{ { 'x', 27 }, { 'y', 3 }, { 'w', 1 },
                                            { 'a', 21 }, { 'b', 6 }, { 'c', 11 } };
  std::map<char, int> unexpected{ { 's', 27 }, { 'e', 3 }, { 'g', 1 },
                                  { 'q', 21 }, { 'i', 6 }, { 'j', 11 } };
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
  // Make sure none of the elements in the unexpected map are found.
  for (const auto& [key, reference_value] : unexpected) {
    int retrieved_value;
    auto found = test_hash_table.retrieve(key, retrieved_value);
    if (found) {  // We must NOT find this key.
      return 1;
    }
  }
  std::cout << "All ok.\n";
  return 0;
}
