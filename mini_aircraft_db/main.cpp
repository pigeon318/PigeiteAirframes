#include <iostream>
#include "aircraft.hpp"
#include "database.hpp"

void outIcaoSResult(Aircraft* icaoSRes){
    if (icaoSRes == nullptr){
        std::cout << "No aircraft with that icao found\n";
    }
    else{
        std::cout << "aircraft with icao " << icaoSRes -> getIcao() << " found" << "\n";
        icaoSRes -> print();
    }
}


int main() {

    Aircraft gdrtb("4072DC", "G-DRTB", "B737-8");
    Aircraft test320("ACDEFG", "G-A3201", "A320");
    Aircraft test3202("SJSIMX", "G-A3202", "A320");
    Aircraft test380("PSNDJS", "G-A3801", "A380");
    Database aircraft_db;

    aircraft_db.add(gdrtb);
    aircraft_db.add(test320);
    aircraft_db.add(test3202);
    aircraft_db.add(test380);
    aircraft_db.listAll();
    Aircraft* icaoT = aircraft_db.findByIcao("4072DC");
    Aircraft* icaoT2 = aircraft_db.findByIcao("abcdef");
    outIcaoSResult(icaoT);
    outIcaoSResult(icaoT2);
    int countA320 = aircraft_db.countByType("A320");
    std::cout << "there are " << countA320 << " A320s\n";

}