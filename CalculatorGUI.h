#pragma once
#include <windows.h>
#include <string>
#include <vector>
#include "Calculator.h"
#include "KeyboardHandler.h"

// The window: draws the screen and buttons and forwards clicks and keys.
// It contains no math.
class CalculatorGUI {
public:
    CalculatorGUI();
    bool create(HINSTANCE instance, int showCommand);
    int run();  // the Windows message loop

private:
    enum class ButtonId {
        MemoryClear, MemoryRecall, MemoryAdd, MemorySubtract, MemoryStore, MemoryList,
        Percent, ClearEntry, Clear, Backspace,
        Reciprocal, Square, SquareRoot, Divide,
        Seven, Eight, Nine, Multiply,
        Four, Five, Six, Subtract,
        One, Two, Three, Add,
        Negate, Zero, Decimal, Equals
    };

    enum class ButtonStyle { Memory, Function, Digit, Accent };

    struct Button {
        ButtonId id;
        std::wstring label;
        ButtonStyle style;
        RECT area;
    };

    Calculator calculator;
    KeyboardHandler keyboard;
    std::vector<Button> buttons;
    HWND window = nullptr;
    int dpi = 96;
    int hovered = -1;  // index of the button under the mouse
    int pressed = -1;  // index of the button being clicked

    static LRESULT CALLBACK windowProcedure(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam);
    LRESULT handleMessage(UINT message, WPARAM wParam, LPARAM lParam);

    void createButtons();
    void layoutButtons();
    int buttonAt(int x, int y) const;
    bool isEnabled(ButtonId id) const;
    void press(ButtonId id);
    void showMemoryList();
    void refresh();

    void paint();
    void drawButton(HDC dc, const Button& button, int index) const;
    void drawText(HDC dc, const std::wstring& text, RECT area, int size, int weight,
                  COLORREF color, UINT align) const;
    int textWidth(HDC dc, const std::wstring& text, int size, int weight) const;
    HFONT makeFont(int size, int weight) const;
    int scale(int pixels) const;  // for high-DPI screens
};
