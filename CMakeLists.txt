cmake_minimum_required(VERSION 4.0)
project(war_game)

set(CMAKE_CXX_STANDARD 20)

add_executable(war_game
        main.cpp
        src/soldier.cpp
        src/archer.cpp
        src/unitgroup.cpp
        src/army.cpp
        src/weather.cpp
        src/location.cpp
        src/building.cpp
        src/war.cpp
        src/swordsman.cpp

)

