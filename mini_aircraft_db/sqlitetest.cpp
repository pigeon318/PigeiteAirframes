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
   
   std::string row_sql = "INSERT INTO aircraft VALUES (?,?,?,?,?,?,?,?)"; 
   sqlite3_stmt* stmt = nullptr;
   int prep_res = sqlite3_prepare_v2(db,row_sql.c_str(),-1,&stmt,nullptr);
   if (prep_res != SQLITE_OK){
        std::cout << sqlite3_errmsg(db) << "\n";
        sqlite3_close(db);
        return 1;
   }
   sqlite3_bind_text(stmt,1,"406A12",-1,SQLITE_TRANSIENT);
   sqlite3_bind_text(stmt,2,"G-TEST",-1,SQLITE_TRANSIENT);
   sqlite3_bind_text(stmt,3,"A319",-1,SQLITE_TRANSIENT);
   sqlite3_bind_int(stmt,4,2005);
   sqlite3_bind_text(stmt,5,"United Kingdom",-1,SQLITE_TRANSIENT);
   sqlite3_bind_text(stmt,6,"Test operator",-1,SQLITE_TRANSIENT);
   sqlite3_bind_text(stmt,7,"Airbus",-1,SQLITE_TRANSIENT);
   sqlite3_bind_text(stmt,8,"A319-111",-1,SQLITE_TRANSIENT);
   int step_res = sqlite3_step(stmt);
   if (step_res != SQLITE_DONE){
    std::cout << sqlite3_errmsg(db) << "\n";
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return 1;

   }
   sqlite3_finalize(stmt);
   std::string icao = "406A12";
   std::string read_sql = "SELECT * FROM aircraft WHERE icao = ?";
   sqlite3_stmt* rsql = nullptr;
   int read_res = sqlite3_prepare_v2(db,read_sql.c_str(),-1,&rsql,nullptr);
   if (read_res != SQLITE_OK){
    std::cout << sqlite3_errmsg(db) << "\n";
    sqlite3_close(db);
    return 1;
   }
   sqlite3_bind_text(rsql,1,icao.c_str(),-1,SQLITE_TRANSIENT);
   int step_read = sqlite3_step(rsql);
   if (step_read == SQLITE_ROW){
    std::cout << "aircraft found with icao " << icao << "\n";
    std::cout << "icao - " << sqlite3_column_text(rsql,0) << "\n";
    std::cout << "registration - " << sqlite3_column_text(rsql,1) << "\n";
    std::cout << "type - " << sqlite3_column_text(rsql,2) << "\n";
    std::cout << "year built - " << sqlite3_column_int(rsql,3) << "\n";
    std::cout << "country of registartion - " << sqlite3_column_text(rsql,4) << "\n";
    std::cout << "operator - " << sqlite3_column_text(rsql,5) << "\n";
    std::cout << "manufacturer - " << sqlite3_column_text(rsql,6) << "\n";
    std::cout << "model - " << sqlite3_column_text(rsql,7) << "\n";
    }
    else if (step_read == SQLITE_DONE){
        std::cout << "no aircraft with icao " << icao << " found\n";
    }
    else{
        std::cout << sqlite3_errmsg(db) << "\n";
        sqlite3_finalize(rsql);
        sqlite3_close(db);
        return 1;
    }
    sqlite3_finalize(rsql);
    sqlite3_close(db);
    return 0;

}