#include <iostream>
#include "acc_db.hpp"
#include "account.hpp"

/// Empty hash table.
/*!
 * Dependencies:
 * @see
 */
int main() {
  AccountDatabase my_db;
  // Get a string representation of the list.
  if (not my_db.m_data_base.empty()) {
    return 1;  // Failed!
  }
  my_db.populate();

  // Retrieve each element
  for (const auto& e : AccountDatabase::m_accounts) {
    if (my_db.m_data_base[e.get_key()] != e) {
      return 1;
    }
  }
  std::cout << "All ok.\n";
  return 0;
}
