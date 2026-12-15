#pragma once
#include "Calculator.h"

// Maps key presses to the same engine calls that the buttons use.
// It does not include <windows.h>, so it can be tested without a window.
class KeyboardHandler {
public:
    explicit KeyboardHandler(Calculator& calculator);

    // For typed characters (also Enter, Backspace and Escape).
    // Returns true if the key was used.
    bool handleCharacter(char key);

    // The Delete key has no character, so it has its own method.
    void handleDelete();

private:
    Calculator& calculator;
};
