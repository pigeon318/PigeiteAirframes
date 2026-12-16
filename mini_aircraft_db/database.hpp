#pragma once
#include "aircraft.hpp"
#include "sqlite/sqlite3.h"
#include <string>
#include <optional>


class Database{
    private:
        sqlite3* db = nullptr;
    public:
        bool add(const Aircraft& a);
        void listAll() const;
        std::optional<Aircraft> findByIcao(const std::string& icao);
        int countByType(const std::string& type) const;
        Database(const std::string& db_name);
        ~Database();
        Database(const Database&) = delete;
        Database& operator=(const Database&) = delete;
};