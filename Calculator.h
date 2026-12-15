#pragma once
#include <string>
#include <vector>
#include "BinaryOperations.h"
#include "UnaryOperations.h"

enum class BinaryType { Add, Subtract, Multiply, Divide };
enum class UnaryType { Reciprocal, Square, SquareRoot, Negate, Percent };

// The calculation engine. It knows nothing about windows or buttons.
// The GUI only calls these public methods and then reads the two text lines.
class Calculator {
public:
    Calculator() = default;
    // No copying: pendingOperation points to objects inside this same object.
    Calculator(const Calculator&) = delete;
    Calculator& operator=(const Calculator&) = delete;

    // Typing
    void inputDigit(int digit);
    void inputDecimalPoint();
    void backspace();
    void clearEntry();   // CE
    void clear();        // C

    // Operations
    void chooseOperator(BinaryType type);
    void applyUnary(UnaryType type);
    void equals();

    // Memory
    void memoryClear();                        // MC
    void memoryRecall();                       // MR
    void memoryRecallAt(std::size_t index);    // chosen from the Mv list
    void memoryAdd();                          // M+
    void memorySubtract();                     // M-
    void memoryStore();                        // MS
    bool hasMemory() const;
    std::vector<std::string> memoryList() const;  // newest first

    // What the screen should show
    std::string getDisplay() const;
    std::string getExpression() const;
    bool hasError() const;

private:
    // Longest number the user can type (a double is exact to about 15 digits).
    static const int MAX_DIGITS = 15;

    // One object of every operation. They are used through Operation pointers.
    Addition addition;
    Subtraction subtraction;
    Multiplication multiplication;
    Division division;
    Reciprocal reciprocal;
    Square square;
    SquareRoot squareRoot;
    Negate negate;
    Percent percent;

    std::string entry = "0";       // the digits being typed
    double currentValue = 0.0;     // shown value when the user is not typing
    double previousValue = 0.0;    // left side of the pending operator
    double repeatValue = 0.0;      // right side reused when "=" is pressed again

    const Operation* pendingOperation = nullptr;  // waiting for its second number
    const Operation* repeatOperation = nullptr;   // last operator used by "="

    bool typing = true;          // true: the display shows "entry"
    bool hasOperand = false;     // a second number was given after the operator
    bool justEvaluated = false;  // "=" was the last key

    std::string history;      // e.g. "5 + 3" (without the pending operator)
    std::string operandText;  // e.g. "sqr(3)" after a single-value operation
    std::string expression;   // the small line above the result
    std::string error;        // empty when everything is fine

    std::vector<double> memory;

    const Operation& binaryOperation(BinaryType type) const;
    const Operation& unaryOperation(UnaryType type) const;

    double value() const;                 // the number currently on screen
    std::string operandString() const;    // that number as written in an expression
    void showValue(double number);        // show a number that was not typed
    void startTyping();                   // prepare for a new number
    void recall(double number);
    void fail(const std::string& message);

    static double checkRange(double number);
    static std::string format(double number);
};
