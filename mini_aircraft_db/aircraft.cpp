#include <iostream>
#include "aircraft.hpp"
#include <string>

std::string Aircraft::getIcao() const {
    return icao;
}
std::string Aircraft::getRegistration() const {
    return registration;
}
std::string Aircraft::getType() const {
    return type;
}

Aircraft::Aircraft(const std::string& icao, const std::string& registration, const std::string& type)
    : icao(icao), registration(registration), type(type) {}
void Aircraft::print() const {
    std::cout << icao << " " << registration << " " << type << "\n";
}