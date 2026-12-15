cmake_minimum_required(VERSION 3.20)
project(A3_Final_GUI)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(GAME_SOURCES
        memory_game.cpp
        SUS.cpp
        Four-in-a-row.cpp
        Misere_game.cpp
        Diamond_Game.cpp
        FourByFour_Game.cpp
        Pyramid_Game.cpp
        Numerical-XO.cpp
        Infinite_Board.cpp
        FiveByFive.cpp
        WORD.cpp)

add_executable(A3_Console main.cpp ${GAME_SOURCES})

add_executable(A3_GUI WIN32 gui_main.cpp ${GAME_SOURCES})

configure_file(dic.txt ${CMAKE_BINARY_DIR}/dic.txt COPYONLY)