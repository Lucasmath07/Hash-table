/*
 * @author: Selan
 * @date November, 28th 2018.
 */

#ifndef ACCOUNT_HPP
#define ACCOUNT_HPP

#include <iostream>
#include <tuple>

/// Represents a bank account.
struct Account {
  std::string m_name;  //!< client name.
  int m_bank_code;     //!< Bank id.
  int m_branch_code;   //!< Branch id.
  int m_number;        //!< Account number.
  float m_balance;     //!< Account balance.

  // Nickname for the account key.
  //using AcctKey = int; //Específico para a versão 1
  //using AcctKey = std::pair <std::string, int> //Especifico para versão 2
  using AcctKey = std::tuple<std::string, int, int, int>; //Especifico para a versão 3
  
  /// Basic constructor.
  Account(std::string n = "<empty>", int bnc = 0, int brc = 0, int nmr = 0, float bal = 0.F);

  /// Returns the account key.
  [[nodiscard]] AcctKey get_key() const;

  /// Stream extractor of the account information.
  friend std::ostream& operator<<(std::ostream& os, const Account& account);
};

/// Compare two accounts
bool operator==(const Account& a, const Account& b);
bool operator!=(const Account& a, const Account& b);

/// Functor that generates a hash number for a given account.
struct KeyHash {
  std::size_t operator()(const Account::AcctKey&) const;
};

// Functor that test two keys for equality.
struct KeyEqual {
  bool operator()(const Account::AcctKey&, const Account::AcctKey&) const;
};

#endif
