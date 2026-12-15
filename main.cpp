// Application entry point.
#include <windows.h>
#include "CalculatorGUI.h"

int WINAPI WinMain(HINSTANCE instance, HINSTANCE, LPSTR, int showCommand) {
    SetProcessDPIAware();  // sharp text on scaled screens

    CalculatorGUI gui;
    if (!gui.create(instance, showCommand)) {
        MessageBoxW(nullptr, L"Could not create the window.", L"Calculator", MB_ICONERROR);
        return 1;
    }
    return gui.run();
}
