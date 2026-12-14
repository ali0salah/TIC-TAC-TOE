cmake_minimum_required(VERSION 3.16)
project(TicTacToeOOP VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

# Pure C++ OOP game engine (zero Qt dependency)
add_library(tictactoe_core STATIC
    src/core/Board.cpp
    src/core/RandomStrategy.cpp
    src/core/MediumStrategy.cpp
    src/core/MinimaxStrategy.cpp
    src/core/Player.cpp
    src/core/HumanPlayer.cpp
    src/core/ComputerPlayer.cpp
    src/core/ScoreBoard.cpp
    src/core/Game.cpp
)

target_include_directories(tictactoe_core
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

if(MSVC)
    target_compile_options(tictactoe_core PRIVATE /W4 /permissive-)
else()
    target_compile_options(tictactoe_core PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Qt6 GUI application
add_executable(tictactoe_gui WIN32
    src/main.cpp
    src/gui/BoardWidget.cpp
    src/gui/MainWindow.cpp
    include/tictactoe/gui/BoardWidget.hpp
    include/tictactoe/gui/MainWindow.hpp
)

target_link_libraries(tictactoe_gui
    PRIVATE
        tictactoe_core
        Qt6::Widgets
)

# Standalone C++ unit test suite
enable_testing()
add_executable(tictactoe_tests
    tests/test_tictactoe.cpp
)

target_link_libraries(tictactoe_tests
    PRIVATE
        tictactoe_core
)

add_test(NAME TicTacToeUnitTests COMMAND tictactoe_tests)
