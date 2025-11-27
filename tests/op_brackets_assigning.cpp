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
  auto curr_size = my_db.m_data_base.size();

  // Retrieve each element
  for (const auto& e : AccountDatabase::m_accounts) {
    if (my_db.m_data_base[e.get_key()] != e) {
      return 1;
    }
  }

  // Change each account balaqnce in the table.
  auto i{ 10 };
  for (const auto& e : AccountDatabase::m_accounts) {
    auto x = my_db.m_data_base[e.get_key()];
    x.m_balance = 100. + i;
    i += 10;
    my_db.m_data_base[e.get_key()] = x;
  }
  // The table size should be the same.
  if (curr_size != my_db.m_data_base.size()) {
    return 1;
  }

  // Check the table if the changes took place.
  i = 10;
  for (const auto& e : AccountDatabase::m_accounts) {
    auto x = my_db.m_data_base[e.get_key()];
    if (x.m_balance != 100. + i) {
      return 1;
    }
    i += 10;
  }
  std::cout << "All ok.\n";
  return 0;
}
