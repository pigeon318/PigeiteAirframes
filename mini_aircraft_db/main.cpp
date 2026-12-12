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
    Database aircraft_db;
    int choice = 0;
    std::cout << "welcome to OpenAirframesV2\n";
    while (choice != 5){
        std::cout << "1) add a aircraft\n";
        std::cout << "2) list all aircraft\n";
        std::cout << "3) search by icao\n";
        std::cout << "4) count amount of aircraft by type\n";
        std::cout << "5) quit\n";
        std::cin >> choice;

        switch (choice) {
            case 1: {
                std::string icao;
                std::string registaration;
                std::string type;
                std::cout << "whats the aircrafts icao hex code?\n";
                std::cin >> icao;
                std::cout << "whats the aircrafts registartion?\n";
                std::cin >> registaration;
                std::cout << "whats the aircrafts type?\n";
                std::cin >> type;
                
                Aircraft new_aircraft(icao,registaration,type);
                bool addAir = aircraft_db.add(new_aircraft);
                if (addAir == false){
                    std::cout << "aircraft with that icao already exsists\n";
                }
                else{
                    std::cout << "added\n";
                }
                break;

            }
            case 2: {
                aircraft_db.listAll();
                break;
            }
            case 3: {
                std::string icao;
                std::cout << "what icao do you want to search for?\n";
                std::cin >> icao;
                Aircraft* res = aircraft_db.findByIcao(icao);
                outIcaoSResult(res);
                break;  
            }
            case 4: {
                std::string type;
                std::cout << "what type do you want to count\n";
                std::cin >> type;
                int amount = aircraft_db.countByType(type);
                std::cout << "there are " << amount << " " << type << "s\n";
                break;
            }
            case 5: {
                break;
            }
            default: {
                std::cout << "invalid option";
                break;
            }
        }
            
    }
    


}