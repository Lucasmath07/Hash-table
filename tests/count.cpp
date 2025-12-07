#include <iostream>
#include <map>
#include "../include/hashtable.hpp"

/*!
 * Dependencies:
 * @see retrieve(), size()
 */
int main() {
  // Prepare both hash tables with the initialize constructor.
  ac::HashTable<int, std::string> htable(9);
  std::map<int, std::string> set1{ { 11, "eleven" },
                                   { 2 * 11, "twenty two" },
                                   { 3 * 11, "thirty three" },
                                   { 4 * 11, "fourty four" } };
  std::map<int, std::string> set2{ { 5, "five" },
                                   { 2 * 11 + 5, "twnety seven" },
                                   { 3 * 11 + 5, "thirty eight" } };
  std::map<int, std::string> set3{ { 2, "seven" }, { 2 * 11 + 2, "twenty four" } };
  // Insert elements from the first set.
  // This should trigger the rehash()
  for (const auto& [key, value] : set1) {
    auto worked = htable.insert(key, value);
    if (not worked) {  // This is a new inserion.
      return 1;
    }
  }
  // Insert more elements to trigger another rehash
  for (const auto& [key, value] : set2) {
    auto worked = htable.insert(key, value);
    if (not worked) {  // This is a new inserion.
      return 1;
    }
  }
  // Insert more elements from set3.
  for (const auto& [key, value] : set3) {
    auto worked = htable.insert(key, value);
    if (not worked) {  // This is a new inserion.
      return 1;
    }
  }
  // Let us compare the number of elements hashed to the same bucket.
  for (const auto& [key, reference_value] : set1) {
    if (htable.count(key) != set1.size()) {  // We must find this key.
      return 1;
    }
  }
  for (const auto& [key, reference_value] : set2) {
    if (htable.count(key) != set2.size()) {  // We must find this key.
      return 1;
    }
  }
  for (const auto& [key, reference_value] : set3) {
    if (htable.count(key) != set3.size()) {  // We must find this key.
      return 1;
    }
  }
  std::cout << "All ok.\n";
  return 0;
}
