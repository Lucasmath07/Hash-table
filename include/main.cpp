#include "hashtable.hpp"
#include <iostream>
#include <string>
int main(){
    ac::HashTable<int, std::string > new_table{{0, "Jonas"}, {1 , "andre"}, {2,"arthur f"}, {3, "Simao"}, {4, "antonio"} };
    std::cout << new_table << std::endl;
    std::cout << new_table.size() << std::endl;
    new_table.insert(1,"arthur r");
    std::cout << new_table << std::endl;
    std::cout << new_table.at(2) << std::endl;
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