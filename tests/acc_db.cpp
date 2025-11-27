/*!
 * Environment preparation for the tests.
 */
#include "acc_db.hpp"

const std::array<Account, AccountDatabase::total_accounts> AccountDatabase::m_accounts{
  Account{ "Alex Bastos", 1, 1668, 54321, 1500.F },
  Account{ "Aline Souza", 1, 1668, 45794, 530.F },
  Account{ "Cristiano Ronaldo", 13, 557, 87629, 150000.F },
  Account{ "Jose Lima", 18, 331, 1231, 850.F },
  Account{ "Saulo Cunha", 116, 666, 1, 5490.F },
  Account{ "Lima Junior", 12, 123, 5671, 150.F },
  Account{ "Carlito Pardo", 28, 506, 9816, 50.F },
  Account{ "Januario Medeiros", 17, 324, 7777, 4850.F },
};

void AccountDatabase::populate() {
  // Insert accounts into the data base (i.e. the hash table).
  for (const auto& e : m_accounts) {
    m_data_base.insert(e.get_key(), e);
  }
}
