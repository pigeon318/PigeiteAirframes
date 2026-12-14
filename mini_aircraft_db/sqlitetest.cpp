#include "sqlite/sqlite3.h"
#include <iostream>
#include <string>

int main(){
    sqlite3* db = nullptr;
    int rc = sqlite3_open("test.db", &db);
    if (rc != SQLITE_OK){
        std::cout << sqlite3_errmsg(db);
        sqlite3_close(db);
        return 1;
    }
    
    std::cout <<  sqlite3_libversion() << "\n";
    std::string sql = "CREATE TABLE IF NOT EXISTS aircraft(icao TEXT PRIMARY KEY,"
    "registration TEXT, type TEXT, year_built INTEGER,"
    "country_of_reg TEXT, op TEXT, manufacturer TEXT, model TEXT);";

    char *errmsg = nullptr;

   int exec_res = sqlite3_exec(db,sql.c_str(),nullptr,nullptr,&errmsg);
   if (exec_res != SQLITE_OK){
    std::cout << errmsg;
    sqlite3_free(errmsg);
    sqlite3_close(db);
    return 1;
   }
   sqlite3_close(db);
   return 0;

}
