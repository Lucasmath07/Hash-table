#include <iostream>
#include <map>
#include "hashtable.hpp"

/*!
 * Dependencies:
 * @see retrieve(), size()
 */
int main() {
  // Prepare both hash tables with the initialize constructor.
  std::map<char, int> reference_hash_table{ { 'a', 27 }, { 'b', 3 }, { 'c', 1 } };
  ac::HashTable<char, int> test_hash_table{ { 'a', 27 }, { 'b', 3 }, { 'c', 1 } };
  // They should have the same number of information.
  if (reference_hash_table.size() != test_hash_table.size()) {
    std::cout << reference_hash_table.size() << std::endl;
    std::cout << test_hash_table.size() << std::endl;

    std::cout << "problema no size\n";
    return 1;
  }
  // Make sure they have the same elements with the same information.
  for (const auto& [key, reference_value] : reference_hash_table) {
    int retrieved_value;
    auto found = test_hash_table.retrieve(key, retrieved_value);
    if (not found) {  // We must find this key.
        std::cout << "problema em encon\n";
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
