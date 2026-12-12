#include "database.hpp"
#include <vector>
#include <iostream>
#include <string>

bool Database::add(const Aircraft& a){
    std::string aIcao = a.getIcao();
    for (Aircraft &n : aircraft){
        if (aIcao == n.getIcao()){
            return false;
        }
    }
    Database::aircraft.push_back(a);
    return true;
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

