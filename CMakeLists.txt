cmake_minimum_required(VERSION 3.10)
project(GAMETRA)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

add_executable(GAMETRA
    src/main.cpp
    src/Games/Numerical_tic_tac_toe/Numerical_tic_tac_toe.cpp
    src/Games/Obstacles_Tic_Tac_Toe/Obstacles_Tic_Tac_Toe.cpp
    src/Games/Infinity_Tic_Tac_Toe/Infinity_Tic_Tac_Toe.cpp
)
