cmake_minimum_required(VERSION 3.30)
project(P_Final)

set(CMAKE_CXX_STANDARD 20)

add_executable(P_Final src/main.cpp
        src/dictionario.cpp
        src/letras.cpp
        src/infopalabra.cpp
        src/bolsaletras.cpp
        include/juegos.h
        src/juegos.cpp)

include_directories(P_Final include
                            lib/tree)