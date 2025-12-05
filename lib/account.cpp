/*!
 * @file: account.cpp
 */
#include "account.hpp"
#include <functional>

#include <utility>

/// Basic constructor.
Account::Account(std::string n, int bnc, int brc, int nmr, float bal)
    : m_name{ std::move(n) }, m_bank_code{ bnc }, m_branch_code{ brc }, m_number{ nmr },
      m_balance{ bal } { /* Empty */ }

/// Returns the account key.
Account::AcctKey Account::get_key() const {
  //return m_number; //Versão 1
  //return std::make_pair(m_name, m_number); //Versão 2
  return std::make_tuple(m_name, m_bank_code, m_branch_code, m_number); //Versão 3
}

std::ostream& operator<<(std::ostream& os, const Account::AcctKey& account_key) {
  const auto& [name, bkid, brid, accn] = account_key;
  return os << "K{" << name << "," << bkid << "," << brid << "," << accn << "}";
}

/// Stream extractor of the account information.
std::ostream& operator<<(std::ostream& os, const Account& account) {
  return os << "[ Client: <" << account.m_name << "> Bank: <" << account.m_bank_code
            << "> Branch: <" << account.m_branch_code << "> Number: <" << account.m_number
            << "> Balance: <" << account.m_balance << "> ]";
}

/// Compare two accounts
bool operator==(const Account& a, const Account& b) {
  return (a.m_name == b.m_name and a.m_bank_code == b.m_bank_code
          and a.m_branch_code == b.m_branch_code and a.m_number == b.m_number
          and a.m_balance == b.m_balance);
}
bool operator!=(const Account& a, const Account& b) { return (not(a == b)); }

std::size_t KeyHash::operator()(const Account::AcctKey& account_key) const {
  const auto& [client_name, bank_id, branch_id, account_number] = account_key;
  return std::hash<std::string>{}(client_name) xor std::hash<int>{}(bank_id)
         xor std::hash<int>{}(branch_id) xor std::hash<int>{}(account_number);
}

// Functor that test two keys for equality.
bool KeyEqual::operator()(const Account::AcctKey& k1_, const Account::AcctKey& k2_) const {
  const auto& [client_name1, bank_id1, branch_id1, account_number1] = k1_;
  const auto& [client_name2, bank_id2, branch_id2, account_number2] = k2_;
  return client_name1 == client_name2 and bank_id1 == bank_id2 and branch_id1 == branch_id2
         and account_number1 == account_number2;
}
