#include "KeyboardHandler.h"

KeyboardHandler::KeyboardHandler(Calculator& calculator) : calculator(calculator) {}

bool KeyboardHandler::handleCharacter(char key) {
    if (key >= '0' && key <= '9') {
        calculator.inputDigit(key - '0');
        return true;
    }

    switch (key) {
        case '.':
        case ',': calculator.inputDecimalPoint(); return true;
        case '+': calculator.chooseOperator(BinaryType::Add); return true;
        case '-': calculator.chooseOperator(BinaryType::Subtract); return true;
        case '*': calculator.chooseOperator(BinaryType::Multiply); return true;
        case '/': calculator.chooseOperator(BinaryType::Divide); return true;
        case '%': calculator.applyUnary(UnaryType::Percent); return true;
        case '=':
        case '\r': calculator.equals(); return true;       // Enter
        case '\b': calculator.backspace(); return true;    // Backspace
        case 27: calculator.clear(); return true;          // Escape
        default: return false;
    }
}

void KeyboardHandler::handleDelete() { calculator.clearEntry(); }
