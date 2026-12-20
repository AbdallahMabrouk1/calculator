#pragma once
#include "Operation.h"

// Each class needs two numbers and overrides execute(a, b).
// "using Operation::execute" keeps the one-argument version visible too.

class Addition : public Operation {
public:
    using Operation::execute;
    std::string name() const override;
    double execute(double a, double b) const override;
};

class Subtraction : public Operation {
public:
    using Operation::execute;
    std::string name() const override;
    double execute(double a, double b) const override;
};

class Multiplication : public Operation {
public:
    using Operation::execute;
    std::string name() const override;
    double execute(double a, double b) const override;
};

class Division : public Operation {
public:
    using Operation::execute;
    std::string name() const override;
    double execute(double a, double b) const override;
};
