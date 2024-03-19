cmake_minimum_required(VERSION 3.24.2)
project(Projeto1)

set(CMAKE_CXX_STANDARD 17)

add_executable(Projeto1 main.cpp
        Data.h
        Data.cpp
        Reservoir.cpp
        Station.cpp
        City.cpp Menu.h Menu.cpp DisplayMenu.h DisplayMenu.cpp)
