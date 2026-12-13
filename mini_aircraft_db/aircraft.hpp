#pragma once

#include <string>

class Aircraft{
private:
    std::string icao;
    std::string registration;
    std::string type;
    int year_built;
    std::string country_of_reg;
    std::string op;
    std::string manufacturer;
    std::string model;
public:
    std::string getIcao() const;
    std::string getRegistration() const;
    std::string getType() const;
    int getYearBuilt() const;
    std::string getCountryOfReg() const;
    std::string getOp() const;
    std::string getManufacturer() const;
    std::string getModel() const;
    Aircraft(const std::string &icao, const std::string &registration, const std::string &type, const int &year_built, const std::string &country_of_reg, const std::string &op , const std::string &manufacturer, const std::string &model);
    void print() const;
};
