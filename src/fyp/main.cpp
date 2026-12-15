#include <iostream>
#include <Windows.h>
#include "C:\dev\automata\src\engine\core\log.h"
#include "C:\dev\automata\src\engine\core\exception.h"



namespace automata{};

// make a style guide.md... although clang format handle most, so just a naming guide. lower case functions and m_Members
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam){
    return DefWindowProc(hwnd,uMsg,wParam,lParam);
};

bool RUNNING = true;


LRESULT window_proc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam){
    switch(uMsg){
        case WM_CLOSE: RUNNING=false; automata::log::info("Window Closing"); break;
        case WM_KEYDOWN: if(wParam == 'A'){
             automata::log::info("A");
        }break;
        default:{
            return DefWindowProc(hwnd,uMsg,wParam,lParam);
        }
    }
    return 0;
};


HWND create_window(){
    HINSTANCE hInst = GetModuleHandleW(nullptr);
    int nCmdShow = SW_SHOWDEFAULT;
    WNDCLASS winClass{};
    winClass.lpszClassName = L"automata";
    winClass.hInstance = hInst;
    winClass.lpfnWndProc = window_proc;
    RegisterClass(&winClass);
    HWND hwnd = CreateWindowEx(0,winClass.lpszClassName,L"automata",WS_OVERLAPPEDWINDOW,CW_USEDEFAULT,CW_USEDEFAULT,CW_USEDEFAULT,CW_USEDEFAULT,
    NULL,NULL,hInst,NULL);
        automata::log::info("Window Setup Successfully");
        if(!hwnd){
        automata::log::error("Create Window Failed");
        return NULL;
    }
    ShowWindow(hwnd,nCmdShow);
    UpdateWindow(hwnd);
    return hwnd;
}





int main(){
    HWND hwnd = create_window();
    MSG msg{};

    try
    {
        while(RUNNING){
        while(PeekMessageW(&msg,hwnd,0,0,PM_REMOVE) != 0){
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }
    }
    catch(const automata::Exception e)
    {
    }
    catch(...){
        std::println(std::cerr, "unknown exception");
    };
    


    return 0;
}

