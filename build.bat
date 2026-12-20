@echo off
rem Build with MinGW g++ (run from the project folder).
cd /d "%~dp0"
if not exist bin mkdir bin
set FLAGS=-std=c++17 -Wall -Wextra -I.
set ENGINE=Calculator.cpp BinaryOperations.cpp UnaryOperations.cpp KeyboardHandler.cpp

echo Running tests...
g++ %FLAGS% CalculatorTests.cpp %ENGINE% -o bin\CalculatorTests.exe -static || goto :error
bin\CalculatorTests.exe || goto :error

echo Building the calculator...
g++ %FLAGS% %ENGINE% CalculatorGUI.cpp main.cpp -o bin\Calculator.exe -mwindows -static -lgdi32 -luser32 || goto :error

echo Done. Run bin\Calculator.exe
pause
exit /b 0

:error
echo BUILD FAILED
pause
exit /b 1
