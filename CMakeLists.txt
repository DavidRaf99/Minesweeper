cmake_minimum_required(VERSION 3.20)
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

project(P2_Minesweeper)

## If you want to link SFML statically
# set(SFML_STATIC_LIBRARIES TRUE)

## In most cases better set in the CMake cache
set(SFML_DIR "C:/Users/ufdav/CLionProjects/SFML-2.5.1-windows-gcc-7.3.0-mingw-64-bit.zip/SFML-2.5
.1/lib/cmake/SFML")

find_package(SFML 2.5.1 COMPONENTS system window graphics audio REQUIRED)
add_executable(P2_Minesweeper src/main.cpp
        src/Game.cpp
        src/Game.hpp
        src/Tile.cpp
        src/Tile.hpp
        src/GameScreen.cpp
        src/GameScreen.hpp
        src/TextureManager.cpp
        src/TextureManager.hpp
        src/Board.cpp
        src/Board.hpp
        src/Constants.hpp
        src/UIControls.cpp
        src/UIControls.hpp
        src/DigitDisplay.cpp
        src/DigitDisplay.hpp
)
target_link_libraries(P2_Minesweeper sfml-system sfml-window sfml-graphics sfml-audio)