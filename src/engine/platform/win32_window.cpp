#include <Windows.h>

#include <GL/gl.h>
#include <errhandlingapi.h>
#include <wingdi.h>
#include <winuser.h>

#include "../external/opengl/glext.h"
#include "../external/opengl/wglext.h"
#include "engine/core/error.h"

#include "engine/platform/win32_window.h"

bool running = true;

PFNWGLCHOOSEPIXELFORMATARBPROC wglChoosePixelFormatARB;
PFNWGLCREATECONTEXTATTRIBSARBPROC wglCreateContextAttribsARB;

LRESULT window_proc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {
        case WM_CLOSE:
            running = false;
            automata::log::info("Window Closing");
            break;
        case WM_KEYDOWN:
            if (wParam == 'A')
            {
                automata::log::info("A");
            }
            break;
        default:
        {
            return DefWindowProc(hwnd, uMsg, wParam, lParam);
        }
    }
    return 0;
};

template <class T>
void resolve_wgl_function_pointers(T &fpn, const char *name)
{
    const auto addr = reinterpret_cast<T>(wglGetProcAddress(name));
    automata::ensure(addr, "Could not resolve wgl function : {}", name);
    fpn = reinterpret_cast<T>(addr);
}
void resolve_wgl_functions(HINSTANCE instance)
{
    WNDCLASS winClass{};
    winClass.lpfnWndProc = DefWindowProc;
    winClass.hInstance = instance;
    winClass.lpszClassName = L"Dummy Window";
    winClass.style = CS_HREDRAW | CS_OWNDC;
    automata::ensure(RegisterClass(&winClass) != 0, "Could not register dummy window. win32 error: {}", GetLastError());
    HWND dummy_window = CreateWindowEx(
        0,
        winClass.lpszClassName,
        winClass.lpszClassName,
        0,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        0,
        0,
        instance,
        0);
    HDC device_context = GetDC(dummy_window);

    auto pixel_format_descriptor = PIXELFORMATDESCRIPTOR{};
    pixel_format_descriptor.nSize = sizeof(pixel_format_descriptor);
    pixel_format_descriptor.nVersion = 1;
    pixel_format_descriptor.iPixelType = PFD_TYPE_RGBA;
    pixel_format_descriptor.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
    pixel_format_descriptor.cAlphaBits = 8;
    pixel_format_descriptor.cColorBits = 32;
    pixel_format_descriptor.iLayerType = PFD_MAIN_PLANE;
    pixel_format_descriptor.cDepthBits = 24;
    pixel_format_descriptor.cStencilBits = 8;

    auto pixel_format = ChoosePixelFormat(device_context, &pixel_format_descriptor);
    automata::ensure(pixel_format != 0, "pixel format failed");
    automata::ensure(
        SetPixelFormat(device_context, pixel_format, &pixel_format_descriptor) == TRUE, "SetPixelFormat Failed");

    HGLRC context = wglCreateContext(device_context);
    automata::ensure(context != nullptr, "wglCreateContext Failed : {}", GetLastError());
    automata::ensure(
        wglMakeCurrent(device_context, context) == TRUE, "wglMakeCurrent context failed {}", GetLastError());
    // todo - need to delete context. should probably write a AutoRelease / RAII thing for resources..

    resolve_wgl_function_pointers(wglChoosePixelFormatARB, "wglChoosePixelFormatARB");
    resolve_wgl_function_pointers(wglCreateContextAttribsARB, "wglCreateContextAttribsARB");

    // unbind
    automata::ensure(wglMakeCurrent(device_context, 0) == TRUE, "Could not unbind context {}", GetLastError());
    ReleaseDC(dummy_window, device_context);
    DestroyWindow(dummy_window);
}

void init_opengl(HDC device_context)
{
    int pixel_format_attribs[] = {
        WGL_DRAW_TO_WINDOW_ARB,
        GL_TRUE,
        WGL_SUPPORT_OPENGL_ARB,
        GL_TRUE,
        WGL_DOUBLE_BUFFER_ARB,
        GL_TRUE,
        WGL_ACCELERATION_ARB,
        WGL_FULL_ACCELERATION_ARB,
        WGL_PIXEL_TYPE_ARB,
        WGL_TYPE_RGBA_ARB,
        WGL_COLOR_BITS_ARB,
        32,
        WGL_DEPTH_BITS_ARB,
        24,
        WGL_STENCIL_BITS_ARB,
        8,
        0};
    int pixel_format = 0;
    UINT num_formats = UINT{};
    automata::ensure(
        wglChoosePixelFormatARB(device_context, pixel_format_attribs, NULL, 1, &pixel_format, &num_formats) == TRUE,
        "failed to choose pixel format {}",
        GetLastError());
    ;
    automata::ensure(num_formats != 0, "cant choose pixel format");

    PIXELFORMATDESCRIPTOR pfd = PIXELFORMATDESCRIPTOR{};
    automata::ensure(
        DescribePixelFormat(device_context, pixel_format, sizeof(pfd), &pfd) != 0, "couldnt describe pixel format");
    automata::ensure(SetPixelFormat(device_context, pixel_format, &pfd) == TRUE, "failed to set pixel format");

    // set ogl version
    int gl_attribs[] = {
        WGL_CONTEXT_MAJOR_VERSION_ARB,
        4,
        WGL_CONTEXT_MINOR_VERSION_ARB,
        6,
        WGL_CONTEXT_PROFILE_MASK_ARB,
        WGL_CONTEXT_CORE_PROFILE_BIT_ARB,
        0,
    };

    auto ctx = wglCreateContextAttribsARB(device_context, 0, gl_attribs);
    automata::ensure(ctx != nullptr, "Failed to create OGL context {}", GetLastError());
    automata::ensure(wglMakeCurrent(device_context, ctx) == TRUE, "Failed to make ctx :{}", GetLastError());
}
#include <algorithm>

namespace automata
{
Window::Window(int width, int height)
    : winClass({})
    , hwnd(nullptr)
{
    HINSTANCE hInst = GetModuleHandleW(nullptr);
    int nCmdShow = SW_SHOWDEFAULT;
    winClass.lpszClassName = L"automata";
    winClass.hInstance = hInst;
    winClass.lpfnWndProc = window_proc;
    RECT rect;
    rect.left = 0;
    rect.top = 0;
    rect.right = width;
    rect.bottom = height;
    AdjustWindowRect(&rect, WS_OVERLAPPEDWINDOW, false);

    auto res = RegisterClass(&winClass);
    automata::ensure(res != 0, "Failed to register class : ", GetLastError());
    hwnd = CreateWindowEx(
        0,
        winClass.lpszClassName,
        L"automata",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        rect.right - rect.left,
        rect.bottom - rect.top,
        NULL,
        NULL,
        hInst,
        NULL);
    automata::ensure(hwnd != nullptr, "Failed to create window. : {}", GetLastError());
    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    automata::log::info("Window Setup Successfully");
    device_context = GetDC(hwnd);
    // resolve ogl functions
    resolve_wgl_functions(hInst);
    // init ogl
    init_opengl(device_context);
}

bool Window::run()
{
    MSG msg{};
    automata::ensure(wglGetCurrentContext() != nullptr, "No current OpenGL context!");
    automata::ensure(wglGetCurrentDC() == device_context, "Wrong OpenGL device context!");
    while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE) != 0)
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    // glViewport(0, 0, 800, 600);
    static float b = 0.0f;
    b = std::clamp<float>(std::abs(std::sinf(b += 0.01)), 0.f, 1.f);
    glClearColor(0.0f, 0.5, b, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    SwapBuffers(device_context);
    return running;
}
Window::~Window()
{
    ReleaseDC(hwnd, device_context);
}
}
