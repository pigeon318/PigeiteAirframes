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
int Aircraft::getYearBuilt() const {
    return year_built;
}
std::string Aircraft::getCountryOfReg() const{
    return country_of_reg;
}
std::string Aircraft::getOp() const {
    return op;
}
std::string Aircraft::getManufacturer() const {
    return manufacturer;
}
std::string Aircraft::getModel() const{
    return model;
}


Aircraft::Aircraft(const std::string &icao, const std::string &registration, const std::string &type, const int &year_built, const std::string &country_of_reg, const std::string &op , const std::string &manufacturer, const std::string &model)
    : icao(icao), registration(registration), type(type) , year_built(year_built), country_of_reg(country_of_reg), op(op), manufacturer(manufacturer), model(model) {}
void Aircraft::print() const {
    std::cout << icao << " " << registration << " " << type << " " << year_built << " " << country_of_reg << " " << op << " " << manufacturer << " " << model << " " <<  "\n";
}