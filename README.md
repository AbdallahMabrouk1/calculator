# OOP Calculator

A Windows-style **Standard Calculator** written in **C++17** with the native **Win32 API**.
The calculation engine is fully separated from the GUI, so it is easy to read, extend and test.

![Calculator screenshot](screenshots/1_chain_running.png)

## Features

- Basic operations: `+`, `-`, `×`, `÷`
- Unary operations: `1/x`, `x²`, `√x`, `+/-`, `%`
- Step-by-step chained calculations: `5 + 3 × 2 =` gives **16** (like the Windows calculator)
- Repeat last operation by pressing `=` again
- Percent behaviour like Windows: `200 + 10%` = 220, `50 × 10%` = 5
- Memory: `MC`, `MR`, `M+`, `M-`, `MS`, and `M▾` to list all stored values
- Full keyboard support
- Error handling: `Cannot divide by zero`, `Result is undefined`, `Invalid input`, `Overflow`
- 54 automated tests for the engine (all passing)

## Screenshots

| Running chain | Result | Divide by zero |
|---|---|---|
| ![](screenshots/1_chain_running.png) | ![](screenshots/2_chain_result.png) | ![](screenshots/3_divide_by_zero.png) |

| Square root | Decimal and memory |
|---|---|
| ![](screenshots/4_square_root.png) | ![](screenshots/5_decimal_and_memory.png) |

> The screenshots were taken by running the Windows `.exe` under Wine on Linux, using a substitute for the Segoe UI font. On a real Windows PC the look is closer to the system calculator.

## Quick start

**Just run it (Windows 64-bit):** download or clone the repo and double-click `bin/Calculator.exe`.
Windows may show an "unsigned program" warning.

### Build from source

**Option A: MinGW (g++)**

1. Install [MSYS2](https://www.msys2.org), open the **UCRT64** terminal and run:
   `pacman -S mingw-w64-ucrt-x86_64-gcc`
2. Add `C:\msys64\ucrt64\bin` to your Windows `PATH`.
3. Double-click `build.bat`. It runs the tests first, then builds `bin\Calculator.exe`.

**Option B: Visual Studio 2019/2022**

1. Install the "Desktop development with C++" workload.
2. Choose **Open a local folder** and select this project (it uses `CMakeLists.txt`).
3. Pick `Calculator.exe` or `CalculatorTests.exe` as the startup item and press F5.

**Option C: CMake (any OS, tests only)**

The engine has no GUI code, so the tests build on Linux and macOS too:

```bash
cmake -S . -B build
cmake --build build
./build/CalculatorTests
```

The GUI target (`Calculator`) is only built on Windows.

## Keyboard shortcuts

| Key | Action |
|---|---|
| `0`-`9`, `.` | Type a number |
| `+` `-` `*` `/` `%` | Operators and percent |
| `Enter` or `=` | Calculate |
| `Backspace` | Delete last digit |
| `Delete` | CE (clear entry) |
| `Esc` | C (clear all) |

## Project structure

```
CalculatorProject/
├── include/                 Headers
│   ├── Operation.h          Abstract base class + CalculatorError
│   ├── BinaryOperations.h   Addition, Subtraction, Multiplication, Division
│   ├── UnaryOperations.h    Reciprocal, Square, SquareRoot, Negate, Percent
│   ├── Calculator.h         Calculation engine
│   ├── KeyboardHandler.h    Keys -> engine calls
│   └── CalculatorGUI.h      Win32 window
├── src/                     Implementations + main.cpp
├── tests/CalculatorTests.cpp
├── screenshots/
├── bin/Calculator.exe       Prebuilt Windows executable
├── CMakeLists.txt
├── build.bat
├── UML_Diagram.png
├── TEST_CASES.md
└── ROADMAP.md               Step-by-step build guide (Arabic)
```

## Design (OOP concepts)

![UML diagram](UML_Diagram.png)

| Concept | Where |
|---|---|
| Abstraction | `Operation` is abstract (pure virtual `name()`) and defines the `execute` interface |
| Inheritance | Nine operation classes derive from `Operation` |
| Polymorphism | `Calculator` calls `execute` through `const Operation*` |
| Encapsulation | Engine state is private; the GUI only uses public methods |
| Separation of concerns | The engine never includes `<windows.h>`, so it can be tested without a window |

`Operation` offers both `execute(a)` and `execute(a, b)`. Each subclass overrides one of them;
calling the other throws `CalculatorError("Invalid operation")`.

## Why Win32 API?

- Part of Windows: nothing to download, no DLLs to ship.
- Pure C++: no HTML, CSS or JavaScript.
- Full control over the layout, so it can match the Windows calculator.

The trade-off is that the drawing code is longer than it would be in Qt. All of it lives in `CalculatorGUI.cpp`.

## Testing

The engine is tested without any window by simulating key presses. See [TEST_CASES.md](TEST_CASES.md)
for the full list of cases and expected results.

```
54 passed, 0 failed
```

## Limitations

- Numbers are `double` (about 15 digits), so some subtractions can show rounding noise, e.g. `100.1 - 100`. The Windows calculator uses higher precision.
- Only Standard mode is included. History and the other Windows modes are not implemented.
- The "Standard" menu icon is decoration only.
- Windows only for the GUI.

## Documentation

- [UML_Diagram.png](UML_Diagram.png): class diagram
- [TEST_CASES.md](TEST_CASES.md): test cases and results
- [ROADMAP.md](ROADMAP.md): how to build the project from scratch (Arabic)
