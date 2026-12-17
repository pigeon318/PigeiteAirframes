#include <string>
#include "validation.hpp"
#include <cctype>

bool isValidIcao(const std::string &icao){
    if(icao.size() != 6){
        return false;
    }
    for (const char c : icao){
        if (!(c >= '0' && c <= '9' || c >= 'a' && c <= 'f')){
            return false;
        }
    }
    return true;
}
std::string normaliseIcao(const std::string &icao){
    std::string copy = icao;
    for (char &c : copy){
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return copy;
}