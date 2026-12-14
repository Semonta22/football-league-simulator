cmake_minimum_required(VERSION 3.16)
project(LaLigaSimulation LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

add_executable(laliga_sim
    main.cpp
    io.cpp
    simulation.cpp
)