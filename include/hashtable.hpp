// @author: Selan
#ifndef HASHTBL_HPP
#define HASHTBL_HPP

#include <cmath>
#include <iomanip>
#include <iostream>
#include <memory>

#include <forward_list>  // forward_list
#include <initializer_list>

namespace ac {  // Associative container

template <class KeyType, class DataType>
struct HashEntry {
  KeyType m_key;    //! Data key
  DataType m_data;  //! The data

  // Regular constructor.
  HashEntry(KeyType key_type, DataType data_type)
      : m_key{ key_type }, m_data{ data_type } { /*Empty*/ }

  

  friend std::ostream& operator<<(std::ostream& os, const HashEntry& hash_entry) {
    // os_ << "{" << he_.m_key << "," << he_.m_data << "}";
    os << hash_entry.m_data;
    return os;
  }

  friend bool operator==(const HashEntry &lhs, const HashEntry &rhs){
    return lhs.m_key == rhs.m_key && lhs.m_data == rhs.m_data;
  }
};

template <class KeyType,
          class DataType,
          class KeyHash = std::hash<KeyType>,
          class KeyEqual = std::equal_to<KeyType>>
class HashTable {
public:
  // Aliases
  using entry_type = HashEntry<KeyType, DataType>;
  using list_type = std::forward_list<entry_type>; //lista encadeada de HashEntry
  using size_type = std::size_t;

  /**
     * @brief Construtor padrão da tabela.
     * Aloca dinamicamente o vetor de dados com tamanho igual ao menor número primo
     * maior ou igual a table_sz.
     * * @param table_sz Tamanho inicial da tabela (Padrão: default_size).
     */
  explicit HashTable(size_type table_sz = default_size) : m_size(find_next_prime(table_sz)), m_count(0) {
    m_table = std::make_unique<list_type[]>(m_size); //aloca o array de listas
  }
  /**
     * @brief Construtor cópia da tabela.
     * Copia m_size, m_count, m_max_load_factor, aloca dinamicamente o vetor de dados e copia os elementos
     * @param source A tabela a ser copiada.
     */
  HashTable(const HashTable& source) : m_size(source.m_size), m_count(source.m_count), m_max_load_factor(source.m_max_load_factor){
    m_table = std::make_unique<list_type[]>(m_size);
    for(size_type i = 0; i < m_size;i++){
      m_table[i] = source.m_table[i]; //copia a lista 
    }
  }

  /**
   * @brief Construtor com initializer list
   * 
   * @param ilist Lista de HashEntry 
   */
  HashTable(const std::initializer_list<entry_type>& ilist){
    m_count = ilist.size() > default_size ? ilist.size() : default_size;
    m_size = find_next_prime(m_count);
    m_table = std::make_unique<list_type[]>(m_size);
    auto list_iterator = ilist.begin();
    size_t i{};
    
    while(list_iterator != ilist.end()){
      //Versão 1
      auto end = (std::hash<KeyType>()(list_iterator->m_key))%m_size;
      //[V]
      //Pensei melhor e acho que não precisa disso aqui não, fica implicito que a pessoa não vai criar uma mapa já com sobrescrita
      // De qualquer forma vou deixar comentado caso decida voltar atrás
      // auto table_prev = m_table[end].before_begin();
      // auto table_iterator = m_table[end].begin();
    
      // //Checagem de sobrescrita de chave
      // while(table_iterator != m_table[end].end()){
      //     if(table_iterator->m_key == list_iterator->m_key){
      //       table_iterator = m_table[end].erase_after(table_prev);
      //       break;
      //     } else{
      //       table_iterator++;
      //       table_prev++;
      //     }
      //   }

        m_table[end].push_front(*list_iterator);
        list_iterator++;
      }
  };  
  //Literalmente só copiei o construtor com source, acho que funciona
  /**
     * @brief Operador =, copia clone em this
     * Copia m_size, m_count, m_max_load_factor, aloca dinamicamente o vetor de dados e copia os elementos
     * @param clone A tabela a ser copiada.
     */
  HashTable& operator=(const HashTable& clone){
    m_size = clone.m_size;
    m_count = clone.m_count;
    m_max_load_factor = clone.m_max_load_factor; 
    m_table = std::make_unique<list_type[]>(m_size);
    for(size_type i = 0; i < m_size;i++){
      m_table[i] = clone.m_table[i]; //copia a lista 
    }
  };
  //Similarmente só copiei o construtor ilist
  /**
   * @brief Operador =, com initializer list
   * 
   * @param ilist Lista de HashEntry 
   */
  HashTable& operator=(const std::initializer_list<entry_type>& ilist){
    m_count = ilist.size() > default_size ? ilist.size() : default_size;
    m_size = find_next_prime(m_count);
    m_table = std::make_unique<list_type[]>(m_size);
    auto list_iterator = ilist.begin();
    size_t i{};
    
    while(list_iterator != ilist.end()){
      //Versão 1
      auto end = (std::hash<KeyType>()(list_iterator->m_key))%m_size;
      m_table[end].push_front(*list_iterator);
        list_iterator++;
      }
      return *this;
  };
  ~HashTable() = default;
  /** 
    * @brief Insere uma (chave, informação) à tabela
    * Calcula a posição de key no vetor USANDO A VERSÃO 1 (std::hash<int>(key))
    * @param key Key to be inserted.
    * @param new_data Data to be associated with the key.
    * @return False if the key is already int he table, true otherwise. 
  */
  bool insert(const KeyType& key, const DataType& new_data){
    m_count++;
    auto end = (std::hash<KeyType>()(key))%m_size;
    entry_type new_entry(key,new_data);
    auto prev = m_table[end].before_begin();
    auto iterator =  m_table[end].begin();
    
    while(iterator != m_table[end].end()){
      if(iterator->m_key == key){
          m_table[end].erase_after(prev);
          m_table[end].push_front(new_entry);
          return false;
        }else{
          prev++;
        iterator++;
      }
    }
    
    m_table[end].push_front(new_entry);
    return true;
  };
  /**
   * @brief Limpa uma tabela.
   */
  void clear(){
    for (size_type i = 0; i < m_size; ++i) {
        m_table[i].clear();
    }
    m_count = 0;
  }
  [[nodiscard]] bool empty() const{
    return m_count == 0;
  }
  /**
   * @brief Recupera a informação associada a chave k.
   * @return True se a chave existe, falso caso contrario.
   */
  bool retrieve(const KeyType& key, DataType& data_item){
    KeyEqual comparator;   //KeyEqual == std::equal_to<KeyType>>
    auto index = (std::hash<KeyType>()(key))%m_size;

    auto prev = m_table[index].before_begin();
    auto current = m_table[index].begin();

    while(current != m_table[index].end()){
      if(comparator(current->m_key, key)){
        data_item = current->m_data;
        return true;
      }
      prev = current;
      ++current;
    }
    return false; 
  }
  /**
   * @brief Altera o tamanho da tabela hash quando o fator de carga é excedido.
   * A função cria uma nova tabela com o tamanho pelo menos2x maior e reinsere 
   * os elementos da tabela anterior recalculando os indices.
   */
  void rehash(){
    size_type new_size = find_next_prime(m_size*2);
    auto new_table = std::make_unique<list_type[]>(new_size);

    for(int i = 0; i < m_size; i++){
      for(auto& current : m_table[i]){
        auto new_index = (std::hash<KeyType>()(current.m_key))%new_size;
        new_table[new_index].push_front(current);
      }
    }
    m_table = std::move(new_table); 
    m_size = new_size;  
  }
  /** 
    * @brief Remove uma (chave, informação) da tabela
    * @param key Key to be erased.
    * @return True if found the key, false otherwise. 
  */
  bool erase(const KeyType& key){
    KeyEqual comparator;   //KeyEqual == std::equal_to<KeyType>>
    auto index = (std::hash<KeyType>()(key))%m_size;

    auto prev = m_table[index].before_begin();
    auto current = m_table[index].begin();
    
    while(current != m_table[index].end()){
      if(comparator(current->m_key, key)){
        m_table[index].erase_after(prev);

        m_count--;
        return true;
      }
      prev = current;
      ++current;

    }
    return false;
  }
  [[nodiscard]] size_type size(){
    return m_count;
  }
  /**
   * @brief Retorna uma referência para o dado associdada a uma chave
   * Lança uma exceção se chave não estiver na tabela
   * @param key Chave a ser procurada
   * @return DataType& Dado associado a chave
   */
  DataType& at(const KeyType& key){
    auto end = (std::hash<KeyType>()(key))%m_size;
    if(m_table[end].empty()){
      throw std::out_of_range("Chave não está na tabela");
    }
    auto iterator =  m_table[end].begin();
    while(iterator != m_table[end].end()){
      if(iterator->m_key == key){
        return iterator->m_data;
      }
    }
      throw std::out_of_range("Chave não está na tabela");
  };

  DataType& operator[](const KeyType& key){
    KeyEqual comparator;   //KeyEqual == std::equal_to<KeyType>>
    auto index = (std::hash<KeyType>()(key))%m_size;

    auto prev = m_table[index].before_begin();
    auto current = m_table[index].begin();
    
    while(current != m_table[index].end()){
      if(comparator(current->m_key, key)){
        return current->m_data;;
      }
      prev = current;
      ++current;
    }
    if (m_count + 1 > m_size * m_max_load_factor) {
        rehash(); 
        
        index = hash_func(key) % m_size; 
    }
    entry_type new_entry(key, DataType{});

    m_table[index].push_front(new_entry);
    m_count++;

    return m_table[index].front().m_data;

  }


  size_type count(const KeyType& key){
    KeyEqual comparator;
    auto index = std::hash<KeyType>()(key)%m_size;
    auto prev = m_table[index].before_begin();
    auto current = m_table[index].begin();
    size_t counter = 0;
    while(current != m_table[index].end()){
      if(comparator(current->m_key, key)){
        counter++;
      }
      prev = current;
      ++current;
    }
    
    return counter;


  }

  void max_load_factor(float new_max_load_factor){
    m_max_load_factor = new_max_load_factor;
  }
  [[nodiscard]] float max_load_factor(){
    return m_max_load_factor;
  }
  friend std::ostream& operator<<(std::ostream& os, const HashTable& ht) {
    // Percorrer cada endereco da tabela.
    for (auto i{ 0 }; i < ht.m_size; ++i) {
      os << "[" << std::setw(2) << i << "]->";
      if (ht.m_table[i].empty()) {
        os << " \"Empty\"\n";
      } else {
        os << "\n";
        for (const auto& item : ht.m_table[i]) {
          os << "    " << item << '\n';
        }
        // std::copy(ht_.m_table[i].begin(), ht_.m_table[i].end(),
        //         std::ostream_iterator<entry_type>(os_, "\n      "));
      }
    }
    return os;
  }

private:
  static bool is_prime(size_t n){
    if(n <= 1){ return false;} 
    if(n <= 3){ return true;}
    if(n%2 == 0){ return false;}

    int limit = std::sqrt(n);
    for (int i = 3; i < limit; i+=2){ //percorre os impares já que o caso dos pares já foi tratado
      if(n % i == 0){return false;}
    }
    return true; //eh primo
  }
  static std::size_t find_next_prime(size_type starting_value){
    while(!is_prime(starting_value)){
      starting_value++;
    }
    return starting_value;
  }

  size_type m_size;              //!< Tamanho da tabela.
  size_type m_count;             //!< Numero de elementos na tabel.
  float m_max_load_factor{ 1.0 };  //!< Load factor.
                                 // std::unique_ptr<std::forward_list<entry_type>[]> m_table;
  std::unique_ptr<list_type[]> m_table;
  // std::list< entry_type > *mp_Table; //!< Tabela de listas para entradas de tabela.
  static const short default_size{ 11 };
};

}  // namespace ac
#endif
