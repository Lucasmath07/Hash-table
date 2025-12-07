#ifndef ACC_DB_HPP
#define ACC_DB_HPP

/*!
 * Environment preparation for the tests.
 */

#include <array>
#include "account.hpp"
#include "../include/hashtable.hpp"

class AccountDatabase {
public:
  static constexpr short total_accounts{ 8 };

  /// List of accounts to play with.
  static const std::array<Account, total_accounts> m_accounts;

  /// This is the hash table we use in the tests.
  ac::HashTable<Account::AcctKey, Account, KeyHash, KeyEqual> m_data_base{ 4 };

  /// Fill up fixed account values.
  void clear() { m_data_base.clear(); }

  /// Insert each pre-fixed account in the hash table for quick access
  void populate();
};
#endif  // ACC_DB_HPP
