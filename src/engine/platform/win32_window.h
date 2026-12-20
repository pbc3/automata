#pragma once
#include "Windows.h"
#include "engine/core/error.h"
#include "engine/core/log.h"

#include <GL/gl.h>
#include <errhandlingapi.h>
#include <wingdi.h>
#include <winuser.h>

#include "../external/opengl/glext.h"
#include "../external/opengl/wglext.h"
#include "engine/core/error.h"


LRESULT window_proc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
void resolve_wgl_func();

namespace automata
{
struct Window
{
    WNDCLASS winClass;
    HWND hwnd;
    HDC device_context;

    Window(int width, int height);
    ~Window();
    bool run();
    void swap_buffers();
};
}
