cmake_minimum_required(VERSION 3.16)
project(CalculatorProject CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# The engine has no GUI code, so the tests build on any system.
add_library(engine
    src/Calculator.cpp
    src/BinaryOperations.cpp
    src/UnaryOperations.cpp
    src/KeyboardHandler.cpp)
target_include_directories(engine PUBLIC include)

add_executable(CalculatorTests tests/CalculatorTests.cpp)
target_link_libraries(CalculatorTests engine)

if(WIN32)
    add_executable(Calculator WIN32 src/CalculatorGUI.cpp src/main.cpp)
    target_link_libraries(Calculator engine gdi32 user32)
endif()

enable_testing()
add_test(NAME engine COMMAND CalculatorTests)
