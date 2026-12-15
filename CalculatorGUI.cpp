#include "CalculatorGUI.h"
#include <windowsx.h>

namespace {

const wchar_t* const CLASS_NAME = L"CalculatorWindow";

// Sizes at 100% scaling.
const int CLIENT_WIDTH = 336;
const int CLIENT_HEIGHT = 540;
const int HEADER_HEIGHT = 48;
const int EXPRESSION_HEIGHT = 26;
const int DISPLAY_HEIGHT = 74;
const int MEMORY_HEIGHT = 34;
const int GRID_TOP = HEADER_HEIGHT + EXPRESSION_HEIGHT + DISPLAY_HEIGHT + MEMORY_HEIGHT;

const COLORREF BACKGROUND = RGB(243, 243, 243);
const COLORREF TEXT = RGB(27, 27, 27);
const COLORREF GREY_TEXT = RGB(105, 105, 105);
const COLORREF DISABLED_TEXT = RGB(180, 180, 180);

// The engine uses UTF-8 strings; Windows wants wide strings.
std::wstring toWide(const std::string& text) {
    const int length = MultiByteToWideChar(CP_UTF8, 0, text.c_str(), -1, nullptr, 0);
    std::wstring wide(length, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, text.c_str(), -1, &wide[0], length);
    wide.resize(length - 1);  // drop the final '\0'
    return wide;
}

// Adds thousands separators to the big number only: 1234567 -> 1,234,567
std::wstring addSeparators(const std::wstring& text) {
    if (text.find(L'e') != std::wstring::npos) return text;

    const std::size_t start = (!text.empty() && text[0] == L'-') ? 1 : 0;
    std::size_t end = text.find(L'.');
    if (end == std::wstring::npos) end = text.size();

    std::wstring result = text;
    for (std::size_t position = end; position > start + 3; position -= 3) {
        result.insert(position - 3, 1, L',');
    }
    return result;
}

}  // namespace

CalculatorGUI::CalculatorGUI() : keyboard(calculator) { createButtons(); }

bool CalculatorGUI::create(HINSTANCE instance, int showCommand) {
    HDC screen = GetDC(nullptr);
    dpi = GetDeviceCaps(screen, LOGPIXELSX);
    ReleaseDC(nullptr, screen);

    WNDCLASSW windowClass = {};
    windowClass.lpfnWndProc = windowProcedure;
    windowClass.hInstance = instance;
    windowClass.lpszClassName = CLASS_NAME;
    windowClass.hCursor = LoadCursor(nullptr, IDC_ARROW);
    windowClass.hIcon = LoadIcon(nullptr, IDI_APPLICATION);
    if (!RegisterClassW(&windowClass)) return false;

    const DWORD style = WS_OVERLAPPEDWINDOW;
    RECT frame = {0, 0, scale(CLIENT_WIDTH), scale(CLIENT_HEIGHT)};
    AdjustWindowRect(&frame, style, FALSE);

    // "this" is passed along so that windowProcedure can find the object.
    window = CreateWindowExW(0, CLASS_NAME, L"Calculator", style, CW_USEDEFAULT, CW_USEDEFAULT,
                             frame.right - frame.left, frame.bottom - frame.top,
                             nullptr, nullptr, instance, this);
    if (window == nullptr) return false;

    ShowWindow(window, showCommand);
    UpdateWindow(window);
    return true;
}

int CalculatorGUI::run() {
    MSG message;
    while (GetMessageW(&message, nullptr, 0, 0) > 0) {
        TranslateMessage(&message);  // creates WM_CHAR from key presses
        DispatchMessageW(&message);
    }
    return static_cast<int>(message.wParam);
}

LRESULT CALLBACK CalculatorGUI::windowProcedure(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    // Windows needs a static function, so we forward to the object.
    if (message == WM_NCCREATE) {
        CREATESTRUCTW* create = reinterpret_cast<CREATESTRUCTW*>(lParam);
        CalculatorGUI* gui = static_cast<CalculatorGUI*>(create->lpCreateParams);
        gui->window = hwnd;
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(gui));
    }
    CalculatorGUI* gui = reinterpret_cast<CalculatorGUI*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    if (gui != nullptr) return gui->handleMessage(message, wParam, lParam);
    return DefWindowProcW(hwnd, message, wParam, lParam);
}

LRESULT CalculatorGUI::handleMessage(UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
        case WM_SIZE:
            layoutButtons();
            refresh();
            return 0;

        case WM_GETMINMAXINFO: {
            MINMAXINFO* info = reinterpret_cast<MINMAXINFO*>(lParam);
            info->ptMinTrackSize.x = scale(CLIENT_WIDTH);
            info->ptMinTrackSize.y = scale(CLIENT_HEIGHT);
            return 0;
        }

        case WM_MOUSEMOVE: {
            const int index = buttonAt(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
            if (index != hovered) {
                hovered = index;
                refresh();
            }
            TRACKMOUSEEVENT track = {sizeof(TRACKMOUSEEVENT), TME_LEAVE, window, 0};
            TrackMouseEvent(&track);  // ask for WM_MOUSELEAVE
            return 0;
        }

        case WM_MOUSELEAVE:
            hovered = -1;
            refresh();
            return 0;

        case WM_LBUTTONDOWN:
        case WM_LBUTTONDBLCLK:
            pressed = buttonAt(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
            SetCapture(window);
            refresh();
            return 0;

        case WM_LBUTTONUP: {
            const int index = buttonAt(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
            const int clicked = (index == pressed) ? index : -1;
            pressed = -1;
            ReleaseCapture();
            if (clicked >= 0 && isEnabled(buttons[clicked].id)) press(buttons[clicked].id);
            refresh();
            return 0;
        }

        case WM_CHAR:
            if (wParam < 128 && keyboard.handleCharacter(static_cast<char>(wParam))) refresh();
            return 0;

        case WM_KEYDOWN:
            if (wParam == VK_DELETE) {
                keyboard.handleDelete();
                refresh();
            }
            return 0;

        case WM_ERASEBKGND:
            return 1;  // paint() fills the background (prevents flicker)

        case WM_PAINT:
            paint();
            return 0;

        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(window, message, wParam, lParam);
}

void CalculatorGUI::createButtons() {
    // The memory row (6 buttons).
    const ButtonStyle m = ButtonStyle::Memory;
    buttons = {
        {ButtonId::MemoryClear, L"MC", m, {}},  {ButtonId::MemoryRecall, L"MR", m, {}},
        {ButtonId::MemoryAdd, L"M+", m, {}},    {ButtonId::MemorySubtract, L"M-", m, {}},
        {ButtonId::MemoryStore, L"MS", m, {}},  {ButtonId::MemoryList, L"M", m, {}},
    };

    // The 6 x 4 grid, row by row, exactly as in the reference picture.
    const ButtonStyle f = ButtonStyle::Function;
    const ButtonStyle d = ButtonStyle::Digit;
    const std::vector<Button> grid = {
        {ButtonId::Percent, L"%", f, {}},        {ButtonId::ClearEntry, L"CE", f, {}},
        {ButtonId::Clear, L"C", f, {}},          {ButtonId::Backspace, L"", f, {}},
        {ButtonId::Reciprocal, L"1/x", f, {}},   {ButtonId::Square, L"x²", f, {}},
        {ButtonId::SquareRoot, L"√x", f, {}}, {ButtonId::Divide, L"÷", f, {}},
        {ButtonId::Seven, L"7", d, {}},          {ButtonId::Eight, L"8", d, {}},
        {ButtonId::Nine, L"9", d, {}},           {ButtonId::Multiply, L"×", f, {}},
        {ButtonId::Four, L"4", d, {}},           {ButtonId::Five, L"5", d, {}},
        {ButtonId::Six, L"6", d, {}},            {ButtonId::Subtract, L"−", f, {}},
        {ButtonId::One, L"1", d, {}},            {ButtonId::Two, L"2", d, {}},
        {ButtonId::Three, L"3", d, {}},          {ButtonId::Add, L"+", f, {}},
        {ButtonId::Negate, L"+/-", d, {}},       {ButtonId::Zero, L"0", d, {}},
        {ButtonId::Decimal, L".", d, {}},        {ButtonId::Equals, L"=", ButtonStyle::Accent, {}},
    };
    buttons.insert(buttons.end(), grid.begin(), grid.end());
}

void CalculatorGUI::layoutButtons() {
    RECT client;
    GetClientRect(window, &client);
    const int margin = scale(4);
    const int gap = scale(1);
    const int width = client.right - 2 * margin;

    const int memoryTop = scale(GRID_TOP - MEMORY_HEIGHT);
    for (int i = 0; i < 6; i++) {
        buttons[i].area = {margin + width * i / 6, memoryTop,
                           margin + width * (i + 1) / 6, scale(GRID_TOP)};
    }

    const int top = scale(GRID_TOP);
    const int height = client.bottom - top - margin;
    for (int i = 0; i < 24; i++) {
        const int row = i / 4;
        const int column = i % 4;
        buttons[6 + i].area = {margin + width * column / 4 + gap, top + height * row / 6 + gap,
                               margin + width * (column + 1) / 4 - gap,
                               top + height * (row + 1) / 6 - gap};
    }
}

int CalculatorGUI::buttonAt(int x, int y) const {
    const POINT point = {x, y};
    for (std::size_t i = 0; i < buttons.size(); i++) {
        if (PtInRect(&buttons[i].area, point)) return static_cast<int>(i);
    }
    return -1;
}

bool CalculatorGUI::isEnabled(ButtonId id) const {
    if (id == ButtonId::MemoryClear || id == ButtonId::MemoryRecall || id == ButtonId::MemoryList) {
        return calculator.hasMemory();
    }
    return true;
}

void CalculatorGUI::press(ButtonId id) {
    switch (id) {
        case ButtonId::MemoryClear: calculator.memoryClear(); break;
        case ButtonId::MemoryRecall: calculator.memoryRecall(); break;
        case ButtonId::MemoryAdd: calculator.memoryAdd(); break;
        case ButtonId::MemorySubtract: calculator.memorySubtract(); break;
        case ButtonId::MemoryStore: calculator.memoryStore(); break;
        case ButtonId::MemoryList: showMemoryList(); break;

        case ButtonId::Percent: calculator.applyUnary(UnaryType::Percent); break;
        case ButtonId::ClearEntry: calculator.clearEntry(); break;
        case ButtonId::Clear: calculator.clear(); break;
        case ButtonId::Backspace: calculator.backspace(); break;

        case ButtonId::Reciprocal: calculator.applyUnary(UnaryType::Reciprocal); break;
        case ButtonId::Square: calculator.applyUnary(UnaryType::Square); break;
        case ButtonId::SquareRoot: calculator.applyUnary(UnaryType::SquareRoot); break;
        case ButtonId::Negate: calculator.applyUnary(UnaryType::Negate); break;

        case ButtonId::Divide: calculator.chooseOperator(BinaryType::Divide); break;
        case ButtonId::Multiply: calculator.chooseOperator(BinaryType::Multiply); break;
        case ButtonId::Subtract: calculator.chooseOperator(BinaryType::Subtract); break;
        case ButtonId::Add: calculator.chooseOperator(BinaryType::Add); break;
        case ButtonId::Equals: calculator.equals(); break;
        case ButtonId::Decimal: calculator.inputDecimalPoint(); break;

        case ButtonId::Zero: calculator.inputDigit(0); break;
        case ButtonId::One: calculator.inputDigit(1); break;
        case ButtonId::Two: calculator.inputDigit(2); break;
        case ButtonId::Three: calculator.inputDigit(3); break;
        case ButtonId::Four: calculator.inputDigit(4); break;
        case ButtonId::Five: calculator.inputDigit(5); break;
        case ButtonId::Six: calculator.inputDigit(6); break;
        case ButtonId::Seven: calculator.inputDigit(7); break;
        case ButtonId::Eight: calculator.inputDigit(8); break;
        case ButtonId::Nine: calculator.inputDigit(9); break;
    }
}

void CalculatorGUI::showMemoryList() {
    const std::vector<std::string> values = calculator.memoryList();
    HMENU menu = CreatePopupMenu();
    for (std::size_t i = 0; i < values.size(); i++) {
        AppendMenuW(menu, MF_STRING, i + 1, toWide(values[i]).c_str());  // id 0 means "nothing"
    }

    POINT point = {buttons[5].area.right, buttons[5].area.bottom};
    ClientToScreen(window, &point);
    const int chosen = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_RIGHTALIGN, point.x, point.y,
                                      0, window, nullptr);
    DestroyMenu(menu);
    if (chosen > 0) calculator.memoryRecallAt(chosen - 1);
}

void CalculatorGUI::refresh() { InvalidateRect(window, nullptr, FALSE); }

void CalculatorGUI::paint() {
    PAINTSTRUCT ps;
    HDC screen = BeginPaint(window, &ps);
    RECT client;
    GetClientRect(window, &client);

    // Draw everything off-screen first, then copy it (no flicker).
    HDC dc = CreateCompatibleDC(screen);
    HBITMAP bitmap = CreateCompatibleBitmap(screen, client.right, client.bottom);
    HGDIOBJ oldBitmap = SelectObject(dc, bitmap);

    HBRUSH background = CreateSolidBrush(BACKGROUND);
    FillRect(dc, &client, background);
    DeleteObject(background);
    SetBkMode(dc, TRANSPARENT);

    // Header: menu icon and mode name (decoration, as in the picture).
    HBRUSH ink = CreateSolidBrush(TEXT);
    for (int i = 0; i < 3; i++) {
        RECT line = {scale(16), scale(18 + i * 6), scale(32), scale(20 + i * 6)};
        FillRect(dc, &line, ink);
    }
    DeleteObject(ink);
    RECT title = {scale(46), 0, client.right, scale(HEADER_HEIGHT)};
    drawText(dc, L"Standard", title, 20, FW_SEMIBOLD, TEXT, DT_LEFT);

    // Expression line.
    RECT expression = {scale(12), scale(HEADER_HEIGHT), client.right - scale(14),
                       scale(HEADER_HEIGHT + EXPRESSION_HEIGHT)};
    drawText(dc, toWide(calculator.getExpression()), expression, 15, FW_NORMAL, GREY_TEXT, DT_RIGHT);

    // Result: make the font smaller until the number fits.
    RECT display = {scale(12), expression.bottom, client.right - scale(14),
                    expression.bottom + scale(DISPLAY_HEIGHT)};
    std::wstring result = toWide(calculator.getDisplay());
    if (!calculator.hasError()) result = addSeparators(result);
    int size = calculator.hasError() ? 30 : 48;
    while (size > 18 && textWidth(dc, result, size, FW_SEMIBOLD) > display.right - display.left) {
        size -= 2;
    }
    drawText(dc, result, display, size, FW_SEMIBOLD, TEXT, DT_RIGHT);

    for (std::size_t i = 0; i < buttons.size(); i++) {
        drawButton(dc, buttons[i], static_cast<int>(i));
    }

    BitBlt(screen, 0, 0, client.right, client.bottom, dc, 0, 0, SRCCOPY);
    SelectObject(dc, oldBitmap);
    DeleteObject(bitmap);
    DeleteDC(dc);
    EndPaint(window, &ps);
}

void CalculatorGUI::drawButton(HDC dc, const Button& button, int index) const {
    const bool isHovered = (index == hovered);
    const bool isPressed = (index == pressed);
    const bool enabled = isEnabled(button.id);
    COLORREF textColor = enabled ? TEXT : DISABLED_TEXT;

    COLORREF fill = BACKGROUND;
    bool filled = true;
    switch (button.style) {
        case ButtonStyle::Memory:
            filled = enabled && (isHovered || isPressed);
            fill = isPressed ? RGB(220, 220, 220) : RGB(232, 232, 232);
            break;
        case ButtonStyle::Function:
            fill = isPressed ? RGB(224, 224, 224) : isHovered ? RGB(236, 236, 236) : RGB(249, 249, 249);
            break;
        case ButtonStyle::Digit:
            fill = isPressed ? RGB(232, 232, 232) : isHovered ? RGB(245, 245, 245) : RGB(255, 255, 255);
            break;
        case ButtonStyle::Accent:
            fill = isPressed ? RGB(50, 130, 200) : isHovered ? RGB(25, 110, 191) : RGB(0, 95, 184);
            textColor = RGB(255, 255, 255);
            break;
    }

    const RECT& area = button.area;
    if (filled) {
        const bool border = button.style == ButtonStyle::Function || button.style == ButtonStyle::Digit;
        HBRUSH brush = CreateSolidBrush(fill);
        HPEN pen = CreatePen(PS_SOLID, 1, border ? RGB(226, 226, 226) : fill);
        HGDIOBJ oldBrush = SelectObject(dc, brush);
        HGDIOBJ oldPen = SelectObject(dc, pen);
        RoundRect(dc, area.left, area.top, area.right, area.bottom, scale(8), scale(8));
        SelectObject(dc, oldBrush);
        SelectObject(dc, oldPen);
        DeleteObject(brush);
        DeleteObject(pen);
    }

    if (button.id == ButtonId::Backspace) {
        // Drawn with lines because not every font has this symbol.
        const int x = (area.left + area.right) / 2;
        const int y = (area.top + area.bottom) / 2;
        HPEN pen = CreatePen(PS_SOLID, scale(1), TEXT);
        HGDIOBJ oldPen = SelectObject(dc, pen);
        const POINT outline[] = {{x - scale(12), y}, {x - scale(5), y - scale(7)},
                                 {x + scale(11), y - scale(7)}, {x + scale(11), y + scale(7)},
                                 {x - scale(5), y + scale(7)}, {x - scale(12), y}};
        Polyline(dc, outline, 6);
        MoveToEx(dc, x - scale(1), y - scale(3), nullptr);
        LineTo(dc, x + scale(6), y + scale(4));
        MoveToEx(dc, x + scale(5), y - scale(3), nullptr);
        LineTo(dc, x - scale(2), y + scale(4));
        SelectObject(dc, oldPen);
        DeleteObject(pen);
        return;
    }

    int size = 16;
    int weight = FW_NORMAL;
    if (button.style == ButtonStyle::Memory) { size = 13; weight = FW_SEMIBOLD; }
    if (button.style == ButtonStyle::Digit) { size = 19; weight = FW_SEMIBOLD; }
    if (button.id == ButtonId::Divide || button.id == ButtonId::Multiply ||
        button.id == ButtonId::Subtract || button.id == ButtonId::Add ||
        button.id == ButtonId::Equals) {
        size = 22;
    }
    drawText(dc, button.label, area, size, weight, textColor, DT_CENTER);

    if (button.id == ButtonId::MemoryList) {
        // Small "down" arrow next to the M, drawn so it does not depend on the font.
        const int x = (area.left + area.right) / 2 + scale(8);
        const int y = (area.top + area.bottom) / 2;
        const POINT arrow[] = {{x, y - scale(1)}, {x + scale(7), y - scale(1)},
                               {x + scale(3), y + scale(3)}};
        HBRUSH brush = CreateSolidBrush(textColor);
        HGDIOBJ oldBrush = SelectObject(dc, brush);
        HGDIOBJ oldPen = SelectObject(dc, GetStockObject(NULL_PEN));
        Polygon(dc, arrow, 3);
        SelectObject(dc, oldBrush);
        SelectObject(dc, oldPen);
        DeleteObject(brush);
    }
}

void CalculatorGUI::drawText(HDC dc, const std::wstring& text, RECT area, int size, int weight,
                             COLORREF color, UINT align) const {
    HFONT font = makeFont(size, weight);
    HGDIOBJ oldFont = SelectObject(dc, font);
    SetTextColor(dc, color);
    DrawTextW(dc, text.c_str(), -1, &area, align | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
    SelectObject(dc, oldFont);
    DeleteObject(font);
}

int CalculatorGUI::textWidth(HDC dc, const std::wstring& text, int size, int weight) const {
    HFONT font = makeFont(size, weight);
    HGDIOBJ oldFont = SelectObject(dc, font);
    SIZE extent = {};
    GetTextExtentPoint32W(dc, text.c_str(), static_cast<int>(text.size()), &extent);
    SelectObject(dc, oldFont);
    DeleteObject(font);
    return extent.cx;
}

HFONT CalculatorGUI::makeFont(int size, int weight) const {
    return CreateFontW(-scale(size), 0, 0, 0, weight, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                       OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                       DEFAULT_PITCH, L"Segoe UI");
}

int CalculatorGUI::scale(int pixels) const { return MulDiv(pixels, dpi, 96); }
