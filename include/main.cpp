#include "hashtable.hpp"
#include <iostream>
#include <string>
int main(){
    ac::HashTable<int, std::string > new_table{{0, "Jonas"}, {1 , "andre"}, {2,"arthur f"}, {3, "Simao"}, {3 , "carlos"}, {4, "antonio"} };
    std::cout << new_table << std::endl;
    std::cout << new_table.size() << std::endl;
    new_table.insert(1,"arthur r");
    std::cout << new_table << std::endl;
    std::cout << new_table.at(2) << std::endl;
    
    
    std::cout << "\n-------------Teste do retrive----------------\n\n";
    //TODO: testar cenarios de erro
    std::string nome{};
    new_table.retrieve(3,nome);
    std::cout << nome << std::endl;
    std::cout << new_table.retrieve(12,nome) << std::endl; ///checando se retorna 0
    std::cout << nome << std::endl;

    std::cout << "\n-------------Teste do count----------------\n\n";
    //TODO: testar cenarios de erro
    ac::HashTable<int, std::string > new_table_1{{0, "Jonas"}, {1 , "andre"}, {2,"arthur f"}, {3, "Simao"}, {3 , "carlos"}, {4, "antonio"} };
    std::cout << new_table_1 << std::endl;
    std::cout << "\ncount return: " <<new_table_1.count(3) << std::endl;

    std::cout << "\n-------------Teste do rehash----------------\n\n";
    ac::HashTable<int, std::string > new_table_2{{0, "Jonas"}, {1 , "andre"}, {2,"arthur f"}, {3, "Simao"}, {3 , "carlos"}, {4, "antonio"} };
    new_table_2.rehash();
    std::cout << new_table_2 << std::endl;
    std::cout << "\n-------------Teste do destrutor----------------\n\n";
    ac::HashTable<int, std::string > new_table_3{{0, "Jonas"}, {1 , "andre"}, {2,"arthur f"}, {3, "Simao"}, {3 , "carlos"}, {4, "antonio"} };
    std::cout << new_table_3 << std::endl;
    
    /*
    std::cout << new_table << std::endl;
    std::cout << new_table.size() << std::endl;
    new_table.erase(1);
    std::cout << new_table << std::endl;
    new_table.insert(4, "roberto");
    std::cout << new_table << std::endl;
    
    */
    
    //new_table.clear();
    //std::cout << new_table << std::endl;
    //std::cout << new_table.size() << std::endl;
    return 0;
}