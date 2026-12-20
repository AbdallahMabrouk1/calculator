#include "UnaryOperations.h"
#include <cmath>

std::string Reciprocal::name() const { return "1/"; }
std::string Square::name() const { return "sqr"; }
std::string SquareRoot::name() const { return "\xE2\x88\x9A"; }  // square root sign
std::string Negate::name() const { return "negate"; }
std::string Percent::name() const { return "%"; }

double Reciprocal::execute(double a) const {
    if (a == 0.0) {
        throw CalculatorError("Cannot divide by zero");
    }
    return 1.0 / a;
}

double Square::execute(double a) const { return a * a; }

double SquareRoot::execute(double a) const {
    if (a < 0.0) {
        throw CalculatorError("Invalid input");
    }
    return std::sqrt(a);
}

double Negate::execute(double a) const { return -a; }

double Percent::execute(double a) const { return a / 100.0; }
