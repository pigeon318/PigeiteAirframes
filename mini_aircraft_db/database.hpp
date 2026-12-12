#pragma once
#include "aircraft.hpp"
#include <vector>
#include <string>


class Database{
    private:
        std::vector<Aircraft> aircraft;
    public:
        void add(const Aircraft& a);
        void listAll() const;
        Aircraft* findByIcao(const std::string& icao);
        int countByType(const std::string& type) const;
};