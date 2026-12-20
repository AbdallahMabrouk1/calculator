#pragma once
#include <stdexcept>
#include <string>

// Thrown when a calculation cannot be done (e.g. division by zero).
class CalculatorError : public std::runtime_error {
public:
    explicit CalculatorError(const std::string& message) : std::runtime_error(message) {}
};

// Abstract base class: the common interface for ALL operations.
// Binary operations override execute(a, b), unary ones override execute(a).
// Calling the version that an operation does not support is an invalid operation.
class Operation {
public:
    virtual ~Operation() = default;

    // Text used on the expression line, e.g. "+" or "sqr".
    virtual std::string name() const = 0;   // pure virtual -> Operation is abstract

    virtual double execute(double a) const {
        (void)a;
        throw CalculatorError("Invalid operation");
    }

    virtual double execute(double a, double b) const {
        (void)a;
        (void)b;
        throw CalculatorError("Invalid operation");
    }
};
