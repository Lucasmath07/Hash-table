#include <iostream>
#include "../include/hashtable.hpp"
/*!
 * Dependencies:
 * @see retrieve(), size()
 */
int main() {
  // Prepare both hash tables with the initialize constructor.
  ac::HashTable<char, int> test_hash_table{ { 'x', 27 }, { 'y', 3 }, { 'w', 1 },
                                            { 'a', 21 }, { 'b', 6 }, { 'c', 11 } };
  // Hash table is not empty.
  if (test_hash_table.empty()) {
    return 1;
  }
  // Clear hash table.
  test_hash_table.clear();
  // Size must NOT be the same as before.
  if (test_hash_table.size() != 0) {
    return 1;
  }
  if (not test_hash_table.empty()) {
    return 1;
  }
  std::cout << "All ok.\n";
  return 0;
}
