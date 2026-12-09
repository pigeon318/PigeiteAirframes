#pragma once

#include <string>

class Aircraft{
private:
    std::string icao;
    std::string registration;
    std::string type;
public:
    std::string getIcao() const;
    std::string getRegistration() const;
    std::string getType() const;
    Aircraft(const std::string &icao, const std::string &registarion, const std::string &type);
    void print() const;
};
