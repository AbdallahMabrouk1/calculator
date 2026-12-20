// Tests for the engine. No window and no <windows.h>: runs on any system.
#include <iostream>
#include <string>
#include "Calculator.h"
#include "KeyboardHandler.h"

namespace {

int passed = 0;
int failed = 0;

// Plays a sequence of keys on a calculator.
// Normal keys: 0-9 . + - * / % =    \b = Backspace
// Extra letters: C clear, E clear entry, r 1/x, s square, q square root, n +/-
//                M MS, P M+, S M-, R MR, L MC
void type(Calculator& calc, const std::string& keys) {
    KeyboardHandler keyboard(calc);
    for (char key : keys) {
        switch (key) {
            case 'C': calc.clear(); break;
            case 'E': calc.clearEntry(); break;
            case 'r': calc.applyUnary(UnaryType::Reciprocal); break;
            case 's': calc.applyUnary(UnaryType::Square); break;
            case 'q': calc.applyUnary(UnaryType::SquareRoot); break;
            case 'n': calc.applyUnary(UnaryType::Negate); break;
            case 'M': calc.memoryStore(); break;
            case 'P': calc.memoryAdd(); break;
            case 'S': calc.memorySubtract(); break;
            case 'R': calc.memoryRecall(); break;
            case 'L': calc.memoryClear(); break;
            default: keyboard.handleCharacter(key); break;
        }
    }
}

void check(const std::string& name, const std::string& actual, const std::string& expected) {
    if (actual == expected) {
        passed++;
        std::cout << "[PASS] " << name << " -> " << actual << "\n";
    } else {
        failed++;
        std::cout << "[FAIL] " << name << ": expected '" << expected << "', got '" << actual << "'\n";
    }
}

void expect(const std::string& name, const std::string& keys, const std::string& display) {
    Calculator calc;
    type(calc, keys);
    check(name, calc.getDisplay(), display);
}

}  // namespace

int main() {
    std::cout << "--- Basic arithmetic ---\n";
    expect("7 + 5 =", "7+5=", "12");
    expect("9 - 12 =", "9-12=", "-3");
    expect("6 x 7 =", "6*7=", "42");
    expect("20 / 8 =", "20/8=", "2.5");

    std::cout << "--- Chain operations ---\n";
    expect("5 + 3 x shows the running result", "5+3*", "8");
    expect("5 + 3 x 2 =", "5+3*2=", "16");
    expect("10 - 4 / 3 + 1 =", "10-4/3+1=", "3");
    expect("changing the operator", "5+*3=", "15");
    expect("5 + = uses 5 twice", "5+=", "10");
    expect("repeated =", "5+3===", "14");
    expect("new number then =", "5+3=10=", "13");
    expect("operator after =", "2+3=*4=", "20");

    std::cout << "--- Unary operations ---\n";
    expect("reciprocal of 4", "4r", "0.25");
    expect("square of 12", "12s", "144");
    expect("square root of 81", "81q", "9");
    expect("negate while typing", "7n", "-7");
    expect("negate twice", "7nn", "7");
    expect("negate a result", "2+3=n", "-5");
    expect("unary inside a chain", "5+9q=", "8");
    expect("200 + 10% =", "200+10%=", "220");
    expect("200 - 10% =", "200-10%=", "180");
    expect("50 x 10% =", "50*10%=", "5");
    expect("% with no operator", "50%", "0");

    std::cout << "--- Decimal numbers ---\n";
    expect("0.1 + 0.2 =", "0.1+0.2=", "0.3");
    expect("1.1 - 1 =", "1.1-1=", "0.1");
    expect("only one decimal point", "1..2.5", "1.25");
    expect("point first", ".5", "0.5");
    expect("2.5 x 4 =", "2.5*4=", "10");

    std::cout << "--- Editing keys ---\n";
    expect("backspace", "123\b", "12");
    expect("backspace to zero", "5\b\b", "0");
    expect("backspace keeps a result", "2+3=\b", "5");
    expect("CE keeps the operation", "8+9E2=", "10");
    expect("C resets everything", "8+9C2=", "2");
    expect("15 digit limit", "1234567890123456789", "123456789012345");

    std::cout << "--- Division by zero ---\n";
    expect("8 / 0 =", "8/0=", "Cannot divide by zero");
    expect("0 / 0 =", "0/0=", "Result is undefined");
    expect("1/x of 0", "0r", "Cannot divide by zero");
    expect("in the middle of a chain", "8/0+", "Cannot divide by zero");
    expect("a digit recovers", "8/0=7", "7");
    expect("operators ignored after error", "8/0=+*", "Cannot divide by zero");

    std::cout << "--- Invalid operations ---\n";
    expect("square root of -9", "9nq", "Invalid input");
    expect("unknown key is ignored", "12abc", "12");
    expect("overflow", "999999999999999ssssss", "Overflow");

    Addition addition;
    Square square;
    const Operation& binary = addition;  // used through the base class (polymorphism)
    const Operation& unary = square;
    check("polymorphism: binary", std::to_string(static_cast<int>(binary.execute(2, 3))), "5");
    check("polymorphism: unary", std::to_string(static_cast<int>(unary.execute(4))), "16");
    for (const Operation* wrong : {&binary, &unary}) {
        std::string message = "no error";
        try {
            if (wrong == &binary) wrong->execute(1.0);
            else wrong->execute(1.0, 2.0);
        } catch (const CalculatorError& e) {
            message = e.what();
        }
        check("wrong number of arguments", message, "Invalid operation");
    }

    std::cout << "--- Memory ---\n";
    expect("MS then MR", "42MCR", "42");
    expect("M+ and M-", "10M5P3SCR", "12");
    expect("MC empties memory", "9MLCR", "0");
    expect("MR as second number", "4MC10+R=", "14");

    std::cout << "--- Expression line ---\n";
    Calculator calc;
    type(calc, "5+3*");
    check("running expression", calc.getExpression(), "5 + 3 \xC3\x97");
    type(calc, "2=");
    check("finished expression", calc.getExpression(), "5 + 3 \xC3\x97 2 =");
    type(calc, "C9q");
    check("unary expression", calc.getExpression(), "\xE2\x88\x9A(9)");

    std::cout << "\n" << passed << " passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}
