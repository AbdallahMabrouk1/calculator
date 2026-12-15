#include "BinaryOperations.h"

// The strings below are UTF-8 bytes, so they work with any source file encoding.
std::string Addition::name() const { return "+"; }
std::string Subtraction::name() const { return "-"; }
std::string Multiplication::name() const { return "\xC3\x97"; }  // multiplication sign
std::string Division::name() const { return "\xC3\xB7"; }        // division sign

double Addition::execute(double a, double b) const { return a + b; }

double Subtraction::execute(double a, double b) const { return a - b; }

double Multiplication::execute(double a, double b) const { return a * b; }

double Division::execute(double a, double b) const {
    if (b == 0.0) {
        // Same messages as the Windows Calculator.
        throw CalculatorError(a == 0.0 ? "Result is undefined" : "Cannot divide by zero");
    }
    return a / b;
}
