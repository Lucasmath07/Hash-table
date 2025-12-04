#include "hashtable.hpp"
#include <iostream>
#include <string>
int main(){
    ac::HashTable<int, std::string > new_table{ {1 , "andre"}, {2,"arthur f"} };
    std::cout << new_table << std::endl;
    std::cout << new_table.size() << std::endl;
    new_table.insert(3,"arthur r");
    std::cout << new_table << std::endl;
    std::cout << new_table.size() << std::endl;
    
    
    new_table.clear();
    std::cout << new_table << std::endl;
    std::cout << new_table.size() << std::endl;
    return 0;
}