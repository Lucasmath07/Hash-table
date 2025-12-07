#include <iostream>
#include <map>
#include "../include/hashtable.hpp"

/*!
 * Dependencies:
 * @see retrieve(), size()
 */
int main() {
  // Prepare both hash tables with the initialize constructor.
  ac::HashTable<char, int> test_hash_table(2);
  std::map<char, int> set1{
    { 'x', 2 }, { 'y', 1 }, { 'w', 4 }, { 'a', 5 }, { 'b', 8 }, { 'c', 7 }
  };
  std::map<char, int> set2{ { 's', 27 }, { 'e', 3 }, { 'g', 1 },
                            { 'q', 21 }, { 'i', 6 }, { 'j', 11 } };
  // Insert elements from the first set.
  // This should trigger the rehash()
  for (const auto& [key, value] : set1) {
    auto worked = test_hash_table.insert(key, value);
    if (not worked) {  // This is a new inserion.
      return 1;
    }
  }
  // Set1 and hash table have the same size.
  if (set1.size() != test_hash_table.size()) {
    return 1;
  }
  // Insert more elements to trigger another rehash
  for (const auto& [key, value] : set2) {
    auto worked = test_hash_table.insert(key, value);
    if (not worked) {  // This is a new inserion.
      return 1;
    }
  }
  // Check whether the hash now has the same elemens as set1 and set2 combined.
  for (const auto& [key, reference_value] : set1) {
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
  for (const auto& [key, reference_value] : set2) {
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
