#include "database.hpp"
#include <vector>
#include <iostream>
#include <string>

void Database::add(const Aircraft& a){
    Database::aircraft.push_back(a);
}
void  Database::listAll() const{
    for (const Aircraft& n : aircraft){
        n.print();
        std::cout << "\n";
    }
}
Aircraft* Database::findByIcao(const std::string& icao){
    for (Aircraft &n : aircraft){
        if (n.getIcao() == icao ){
            return &n;
        }
    }
    return nullptr;
}
int Database::countByType(const std::string &type) const{
    int amount = 0;
    for (const Aircraft &n : aircraft){
        if (n.getType() == type){
            amount++;
        }
    }
    return amount;
}

