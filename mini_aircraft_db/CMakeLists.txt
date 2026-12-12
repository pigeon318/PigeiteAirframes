cmake_minimum_required(VERSION 3.20)
project(OpenAirframesV2 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(main main.cpp aircraft.cpp database.cpp)
target_compile_options(main PRIVATE -Wall -Wextra)