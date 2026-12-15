cmake_minimum_required(VERSION 3.16)
project(BoardGames CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ---- All the game classes (everything EXCEPT main.cpp, GUI_Main.cpp and XO-Windows.cpp) ----
add_library(games STATIC
        Numerical-XO.cpp        # <- change the name if your Numerical .cpp is called differently
        Infinite_Board.cpp
        memory_game.cpp
        SUS.cpp
        Four-in-a-row.cpp
        FiveByFive.cpp
        WORD.cpp
        Misere_game.cpp
        Diamond_Game.cpp
        FourByFour_Game.cpp
        Pyramid_Game.cpp
)

# ---- 1) Console version (main.cpp) ----
add_executable(BoardGames_Console main.cpp)
target_link_libraries(BoardGames_Console PRIVATE games)

# ---- 2) GUI version (GUI_Main.cpp) - Windows only ----
if (WIN32)
    add_executable(BoardGames_GUI WIN32 GUI_Main.cpp)   # WIN32 = no black console window
    target_link_libraries(BoardGames_GUI PRIVATE games)
endif ()

# ---- Word game reads "dic.txt" from the folder the program runs in ----
# CLion runs the program from the build folder, so copy the file there.
configure_file(dic.txt ${CMAKE_BINARY_DIR}/dic.txt COPYONLY)
