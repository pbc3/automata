#include <iostream>
#include <Windows.h>
#include "C:\dev\automata\src\engine\core\log.h"


namespace automata{};

// make a style guide.md... although clang format handle most, so just a naming guide. lower case functions and m_Members
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam){
    return DefWindowProc(hwnd,uMsg,wParam,lParam);
};


int main(){
    HINSTANCE hInst = GetModuleHandleW(nullptr);

    WNDCLASS winClass{};
    winClass.lpszClassName = L"automata";
    winClass.hInstance = hInst;
    winClass.lpfnWndProc = WindowProc;

    RegisterClass(&winClass);

   HWND hwnd = CreateWindowEx(0,winClass.lpszClassName,L"automata",WS_OVERLAPPEDWINDOW,CW_USEDEFAULT,CW_USEDEFAULT,CW_USEDEFAULT,CW_USEDEFAULT,
    NULL,NULL,hInst,NULL);

    automata::log::info("Window Setup Successfully");
    automata::log::warn("memory {} is leaking");
    automata::log::error("null deref");
    
    if(!hwnd){
        std::cerr << "window create failed";
        return -1;
    }

    ShowWindow(hwnd,0);

    return 0;
}

