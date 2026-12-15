#include "Calculator.h"
#include <cmath>
#include <sstream>

// ---------- Typing ----------

void Calculator::inputDigit(int digit) {
    if (digit < 0 || digit > 9) return;
    if (hasError()) clear();
    startTyping();

    if (entry == "0") entry.clear();
    if (entry == "-0") entry = "-";

    int digits = 0;
    for (char c : entry) {
        if (c >= '0' && c <= '9') digits++;
    }
    if (digits >= MAX_DIGITS) return;

    entry += static_cast<char>('0' + digit);
}

void Calculator::inputDecimalPoint() {
    if (hasError()) clear();
    startTyping();
    if (entry.find('.') == std::string::npos) entry += '.';
}

void Calculator::backspace() {
    if (hasError()) {
        clear();
        return;
    }
    if (justEvaluated) {  // after "=" only the expression line is erased
        expression.clear();
        return;
    }
    if (!typing) return;  // a calculated result cannot be edited

    entry.pop_back();
    if (entry.empty() || entry == "-" || entry == "-0") entry = "0";
}

void Calculator::clearEntry() {
    if (hasError() || justEvaluated) {
        clear();
        return;
    }
    entry = "0";
    typing = true;
    hasOperand = true;
    operandText.clear();
    expression = pendingOperation ? history + " " + pendingOperation->name() : "";
}

void Calculator::clear() {
    entry = "0";
    currentValue = previousValue = repeatValue = 0.0;
    pendingOperation = repeatOperation = nullptr;
    typing = true;
    hasOperand = justEvaluated = false;
    history.clear();
    operandText.clear();
    expression.clear();
    error.clear();
    // Memory is deliberately kept: only MC erases it.
}

// ---------- Operations ----------

void Calculator::chooseOperator(BinaryType type) {
    if (hasError()) return;
    const Operation& next = binaryOperation(type);

    try {
        if (pendingOperation == nullptr) {
            // First number of a new chain.
            history = operandString();
            previousValue = value();
        } else if (hasOperand) {
            // Chain: finish the waiting operation first (5 + 3 x -> 8).
            history += " " + pendingOperation->name() + " " + operandString();
            previousValue = checkRange(pendingOperation->execute(previousValue, value()));
        }
        // Otherwise the user only changed their mind about the operator.
    } catch (const CalculatorError& e) {
        expression = history;
        fail(e.what());
        return;
    }

    pendingOperation = &next;
    expression = history + " " + next.name();
    showValue(previousValue);
    hasOperand = false;
    justEvaluated = false;
    operandText.clear();
}

void Calculator::applyUnary(UnaryType type) {
    if (hasError()) return;

    // While typing, +/- only changes the sign of the typed text.
    if (type == UnaryType::Negate && typing && !justEvaluated && (pendingOperation == nullptr || hasOperand)) {
        if (entry[0] == '-') entry.erase(0, 1);
        else if (value() != 0.0) entry = "-" + entry;
        return;
    }

    const Operation& operation = unaryOperation(type);
    const std::string before = operandString();
    double result = 0.0;

    try {
        result = operation.execute(value());

        if (type == UnaryType::Percent) {
            // Windows rules: 200 + 10% means 10% of 200,
            // but 50 x 10% just means 50 x 0.1.
            if (pendingOperation == nullptr) {
                result = 0.0;
            } else if (pendingOperation == &addition || pendingOperation == &subtraction) {
                result *= previousValue;
            }
        }
        result = checkRange(result);
    } catch (const CalculatorError& e) {
        expression = operation.name() + "(" + before + ")";
        fail(e.what());
        return;
    }

    operandText = (type == UnaryType::Percent) ? format(result)
                                               : operation.name() + "(" + before + ")";
    expression = pendingOperation
                     ? history + " " + pendingOperation->name() + " " + operandText
                     : operandText;
    showValue(result);
    hasOperand = true;
    justEvaluated = false;
}

void Calculator::equals() {
    if (hasError()) {
        clear();
        return;
    }

    const Operation* operation = nullptr;
    double left = 0.0;
    double right = 0.0;

    if (pendingOperation != nullptr) {
        operation = pendingOperation;
        left = previousValue;
        right = hasOperand ? value() : previousValue;  // "5 + =" gives 10
        const std::string rightText = hasOperand ? operandString() : format(right);
        expression = history + " " + operation->name() + " " + rightText + " =";
    } else if (repeatOperation != nullptr) {
        operation = repeatOperation;  // pressing "=" again repeats the last step
        left = value();
        right = repeatValue;
        expression = format(left) + " " + operation->name() + " " + format(right) + " =";
    } else {
        expression = operandString() + " =";
        showValue(value());
        justEvaluated = true;
        operandText.clear();
        return;
    }

    try {
        showValue(checkRange(operation->execute(left, right)));
    } catch (const CalculatorError& e) {
        fail(e.what());
        return;
    }

    repeatOperation = operation;
    repeatValue = right;
    pendingOperation = nullptr;
    hasOperand = false;
    justEvaluated = true;
    history.clear();
    operandText.clear();
}

// ---------- Memory ----------

void Calculator::memoryClear() { memory.clear(); }

void Calculator::memoryStore() {
    if (hasError()) return;
    memory.push_back(value());
    showValue(value());  // the next digit starts a new number
}

void Calculator::memoryAdd() {
    if (hasError()) return;
    if (memory.empty()) memory.push_back(0.0);
    memory.back() += value();
    showValue(value());
}

void Calculator::memorySubtract() {
    if (hasError()) return;
    if (memory.empty()) memory.push_back(0.0);
    memory.back() -= value();
    showValue(value());
}

void Calculator::memoryRecall() {
    if (!memory.empty()) recall(memory.back());
}

void Calculator::memoryRecallAt(std::size_t index) {
    // index 0 is the newest value, as shown in the list.
    if (index < memory.size()) recall(memory[memory.size() - 1 - index]);
}

bool Calculator::hasMemory() const { return !memory.empty(); }

std::vector<std::string> Calculator::memoryList() const {
    std::vector<std::string> list;
    for (std::size_t i = memory.size(); i > 0; i--) {
        list.push_back(format(memory[i - 1]));
    }
    return list;
}

// ---------- Output ----------

std::string Calculator::getDisplay() const {
    if (hasError()) return error;
    return typing ? entry : format(currentValue);
}

std::string Calculator::getExpression() const { return expression; }

bool Calculator::hasError() const { return !error.empty(); }

// ---------- Private helpers ----------

const Operation& Calculator::binaryOperation(BinaryType type) const {
    switch (type) {
        case BinaryType::Add: return addition;
        case BinaryType::Subtract: return subtraction;
        case BinaryType::Multiply: return multiplication;
        case BinaryType::Divide: return division;
    }
    throw CalculatorError("Invalid operation");
}

const Operation& Calculator::unaryOperation(UnaryType type) const {
    switch (type) {
        case UnaryType::Reciprocal: return reciprocal;
        case UnaryType::Square: return square;
        case UnaryType::SquareRoot: return squareRoot;
        case UnaryType::Negate: return negate;
        case UnaryType::Percent: return percent;
    }
    throw CalculatorError("Invalid operation");
}

double Calculator::value() const { return typing ? std::stod(entry) : currentValue; }

std::string Calculator::operandString() const {
    return operandText.empty() ? format(value()) : operandText;
}

void Calculator::showValue(double number) {
    currentValue = number;
    typing = false;
}

void Calculator::startTyping() {
    if (typing && !justEvaluated) return;  // already typing this number

    entry = "0";
    typing = true;
    justEvaluated = false;
    hasOperand = true;
    operandText.clear();
    expression = pendingOperation ? history + " " + pendingOperation->name() : "";
}

void Calculator::recall(double number) {
    if (hasError()) clear();
    showValue(number);
    hasOperand = true;
    justEvaluated = false;
    operandText.clear();
    expression = pendingOperation ? history + " " + pendingOperation->name() : "";
}

void Calculator::fail(const std::string& message) {
    error = message;
    pendingOperation = repeatOperation = nullptr;
}

double Calculator::checkRange(double number) {
    if (!std::isfinite(number)) throw CalculatorError("Overflow");
    return number;
}

std::string Calculator::format(double number) {
    if (number == 0.0) return "0";  // also turns "-0" into "0"
    std::ostringstream out;
    out.precision(MAX_DIGITS);      // hides noise such as 0.30000000000000004
    out << number;
    return out.str();
}
