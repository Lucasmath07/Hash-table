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
  Account temp;
  size_t i(0);
  // Inserindo as contas na tabela hash.
  for (const auto& e : AccountDatabase::m_accounts) {
    my_db.m_data_base.insert(e.get_key(), e);
    if (++i != my_db.m_data_base.size()) {
      std::cout << "Size differs...\n";
      return 1;
    }
    // std::cout << ">>> Inserindo \"" << e.m_name << "\"\n";
    // std::cout << ">>> Tabela Hash de Contas depois da insercao: \n" << ht_accounts <<
    // std::endl;
    //  Unit test for insertion
    my_db.m_data_base.retrieve(e.get_key(), temp);
    if (temp != e) {
      std::cout << "temp retrieved\n";
      return 1;
    }
  }
  std::cout << "All ok.\n";
  return 0;
}
