#pragma once
#include "Windows.h"
#include "engine/core/log.h"
#include "engine/core/error.h"



LRESULT window_proc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
void resolve_wgl_func();

namespace automata{
    struct Window{
    WNDCLASS winClass;
    HWND hwnd;
    HDC device_context;

    
    Window(int width, int height);
    ~Window();
    bool run();
};
}
