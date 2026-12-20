#include <iostream>
#include "aircraft.hpp"
#include "database.hpp"
#include <limits>
#include "validation.hpp"

void outIcaoSResult(const std::optional<Aircraft>& icaoSRes){
    if (!icaoSRes){
        std::cout << "No aircraft with that icao found\n";
    }
    else{
        std::cout << "aircraft with icao " << icaoSRes -> getIcao() << " found" << "\n";
        icaoSRes -> print();
    }
}

void discardLine(){
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}


int main() {
    Database aircraft_db("pigeiteairframes.db");
    int choice = 0;
    std::cout << "welcome to Pigeite Airframes\n";
    while (choice != 5){
        std::cout << "1) add a aircraft\n";
        std::cout << "2) list all aircraft\n";
        std::cout << "3) search by icao\n";
        std::cout << "4) count amount of aircraft by type\n";
        std::cout << "5) quit\n";
        std::cin >> choice;
        if(!std::cin){
            if (std::cin.eof() == true){
                return 0;
            }
            discardLine();
            std::cout << "invalid option\n";
            continue;
        }


        switch (choice) {
                        case 1: {
                std::string icao;
                std::string registaration;
                std::string type;
                std::cout << "whats the aircrafts icao hex code?\n";
                std::cin >> icao;
                icao = normaliseIcao(icao);
                bool val = isValidIcao(icao);
                if (val == false){
                    std::cout << "error icao must be 6 digits long and only made of valid hex digits\n";
                    if (std::cin.eof() == true){
                        return 0;
                    }
                    discardLine();
                    break;
                }
                std::cout << "whats the aircrafts registartion?\n";
                std::cin >> registaration;
                std::cout << "whats the aircrafts type? (simple type like B737 no detail)\n";
                std::cin >> type;
                int year_built = 0;
                std::string country_of_reg;
                std::string op;
                std::string manufacturer;
                std::string model;
                std::cout << "what year was the aircraft built?\n";
                std::cin >> year_built;
                if(!std::cin){
                    if (std::cin.eof() == true){
                        return 0;
                    }
                    discardLine();
                    std::cout << "something went wrong\n";
                    break;
                    }
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "whats the aircrafts country of registration?\n";
                std::getline(std::cin, country_of_reg);
                std::cout << "whats the aircrafts operator?\n";
                std::getline(std::cin, op);
                std::cout << "whats the aircrafts model? such as B737-86N\n";
                std::getline(std::cin, model);
                std::cout << "whats the aircrafts manufacterer?\n";
                std::getline(std::cin, manufacturer);


                
                Aircraft new_aircraft(icao,registaration,type,year_built,country_of_reg,op,manufacturer,model);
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
                icao = normaliseIcao(icao);
                bool val = isValidIcao(icao);
                if (val == false){
                    std::cout << "error icao must be 6 digits long and only made of valid hex digits\n";
                    if (std::cin.eof() == true){
                        return 0;
                    }
                    discardLine();
                    break;
                }
                auto res = aircraft_db.findByIcao(icao);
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
                std::cout << "invalid option\n";
                break;
            }
        }
            
    }
    


}