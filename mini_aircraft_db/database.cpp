#include "database.hpp"
#include "sqlite/sqlite3.h"
#include <iostream>
#include <string>
#include <optional>
#include "validation.hpp"

static std::string colText(sqlite3_stmt* stmt, int col){
    const unsigned char* text = sqlite3_column_text(stmt, col);
    if (text == nullptr){
        return "";
    }
    return std::string(reinterpret_cast<const char*>(text));
}

Database::Database(const std::string& db_name){
    int open_res = sqlite3_open(db_name.c_str(),&db);
    if (open_res != SQLITE_OK){
        std::cout << sqlite3_errmsg(db) << "\n";
        sqlite3_close(db);
        db = nullptr;
        return;
    }
    else{
        std::string sql = "CREATE TABLE IF NOT EXISTS aircraft(icao TEXT PRIMARY KEY,"
        "registration TEXT, type TEXT, year_built INTEGER,"
        "country_of_reg TEXT, op TEXT, manufacturer TEXT, model TEXT);";
        char *errmsg = nullptr;
        int create_res = sqlite3_exec(db,sql.c_str(),nullptr,nullptr,&errmsg);
        if (create_res != SQLITE_OK){
            std::cout << errmsg << "\n";
            sqlite3_free(errmsg);
            sqlite3_close(db);
            db = nullptr;
            return;
   }
    }
}
Database::~Database() {
    sqlite3_close(db);
}
bool Database::add(const Aircraft &a){
    if (db == nullptr){
        return false;
    }
   std::string icao = a.getIcao();
   std::string nicao = normaliseIcao(icao);
   if (isValidIcao(nicao) == false){
        return false;
   }
   std::string row_sql = "INSERT INTO aircraft VALUES (?,?,?,?,?,?,?,?)"; 
   sqlite3_stmt* stmt = nullptr;
   int prep_res = sqlite3_prepare_v2(db,row_sql.c_str(),-1,&stmt,nullptr);
   if (prep_res != SQLITE_OK){
        std::cout << sqlite3_errmsg(db) << "\n";
        return false;
   }
   sqlite3_bind_text(stmt,1,nicao.c_str(),-1,SQLITE_TRANSIENT);
   sqlite3_bind_text(stmt,2,a.getRegistration().c_str(),-1,SQLITE_TRANSIENT);
   sqlite3_bind_text(stmt,3,a.getType().c_str(),-1,SQLITE_TRANSIENT);
   sqlite3_bind_int(stmt,4,a.getYearBuilt());
   sqlite3_bind_text(stmt,5,a.getCountryOfReg().c_str(),-1,SQLITE_TRANSIENT);
   sqlite3_bind_text(stmt,6,a.getOp().c_str(),-1,SQLITE_TRANSIENT);
   sqlite3_bind_text(stmt,7,a.getManufacturer().c_str(),-1,SQLITE_TRANSIENT);
   sqlite3_bind_text(stmt,8,a.getModel().c_str(),-1,SQLITE_TRANSIENT);
   int step_res = sqlite3_step(stmt);
   if (step_res != SQLITE_DONE){
    if (step_res == SQLITE_CONSTRAINT){
        sqlite3_finalize(stmt);
        return false;
    }
    std::cout << sqlite3_errmsg(db) << "\n";
    sqlite3_finalize(stmt);
    return false;
   }
   sqlite3_finalize(stmt);
   return true;
}
std::optional<Aircraft> Database::findByIcao(const std::string& icao){
    if (db == nullptr){
        return std::nullopt;
    }
       std::string read_sql = "SELECT * FROM aircraft WHERE icao = ?";
    std::string nicao = normaliseIcao(icao);
   sqlite3_stmt* rsql = nullptr;
   int read_res = sqlite3_prepare_v2(db,read_sql.c_str(),-1,&rsql,nullptr);
   if (read_res != SQLITE_OK){
    std::cout << sqlite3_errmsg(db) << "\n";
    return std::nullopt;
   }
   sqlite3_bind_text(rsql,1,nicao.c_str(),-1,SQLITE_TRANSIENT);
   int step_read = sqlite3_step(rsql);
   if (step_read == SQLITE_ROW){
     Aircraft plane(colText(rsql,0), colText(rsql,1), colText(rsql,2), sqlite3_column_int(rsql,3), colText(rsql,4), colText(rsql,5), colText(rsql,6), colText(rsql,7));
    sqlite3_finalize(rsql);
     return plane;
    }
    else if (step_read == SQLITE_DONE){
        sqlite3_finalize(rsql);
        return std::nullopt;
    }
    else{
        std::cout << sqlite3_errmsg(db) << "\n";
        sqlite3_finalize(rsql);
        return std::nullopt;
}
}
int Database::countByType(const std::string& type) const{
    if (db == nullptr){
        return 0;
    }
    std::string csql = "SELECT COUNT(*) FROM aircraft WHERE type = ?";
    sqlite3_stmt* cstmt = nullptr;
   int prep_res = sqlite3_prepare_v2(db, csql.c_str(), -1, &cstmt, nullptr);
   if (prep_res != SQLITE_OK){
        std::cout << sqlite3_errmsg(db) << "\n";
        return 0;
   }
    sqlite3_bind_text(cstmt,1,type.c_str(),-1,SQLITE_TRANSIENT);
    int count = 0;
    int step_count = sqlite3_step(cstmt);
    if (step_count == SQLITE_ROW){
        count = sqlite3_column_int(cstmt,0);
    }
    sqlite3_finalize(cstmt);
    return count;
}
void Database::listAll() const{
    if (db == nullptr){
        return;
    }
    std::string sql = "SELECT * FROM aircraft;";
    sqlite3_stmt* stmt = nullptr;
    int prep_lall = sqlite3_prepare_v2(db,sql.c_str(),-1,&stmt,nullptr);
    if (prep_lall != SQLITE_OK){
        std::cout << sqlite3_errmsg(db) << "\n";
        return;
    }
    while (sqlite3_step(stmt) == SQLITE_ROW){
        Aircraft plane(colText(stmt,0), colText(stmt,1), colText(stmt,2), sqlite3_column_int(stmt,3), colText(stmt,4), colText(stmt,5), colText(stmt,6), colText(stmt,7));
        plane.print();
    }
    sqlite3_finalize(stmt);
}