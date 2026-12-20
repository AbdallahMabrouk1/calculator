cmake_minimum_required(VERSION 3.16)
project(CalculatorProject CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# The engine has no GUI code, so the tests build on any system.
add_library(engine
    Calculator.cpp
    BinaryOperations.cpp
    UnaryOperations.cpp
    KeyboardHandler.cpp)
target_include_directories(engine PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(CalculatorTests CalculatorTests.cpp)
target_link_libraries(CalculatorTests engine)

if(WIN32)
    add_executable(Calculator WIN32 CalculatorGUI.cpp main.cpp)
    target_link_libraries(Calculator engine gdi32 user32)
endif()

enable_testing()
add_test(NAME engine COMMAND CalculatorTests)
