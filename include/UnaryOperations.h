#pragma once
#include "Operation.h"

// Each class needs one number and overrides execute(a).

class Reciprocal : public Operation {
public:
    using Operation::execute;
    std::string name() const override;
    double execute(double a) const override;
};

class Square : public Operation {
public:
    using Operation::execute;
    std::string name() const override;
    double execute(double a) const override;
};

class SquareRoot : public Operation {
public:
    using Operation::execute;
    std::string name() const override;
    double execute(double a) const override;
};

class Negate : public Operation {
public:
    using Operation::execute;
    std::string name() const override;
    double execute(double a) const override;
};

// Turns a percentage into a fraction (50 -> 0.5).
// The Calculator decides what the fraction is applied to.
class Percent : public Operation {
public:
    using Operation::execute;
    std::string name() const override;
    double execute(double a) const override;
};
