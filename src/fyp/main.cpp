#include <iostream>
#include <Windows.h>


// make a style guide.md... although clang format handle most, so just a naming guide. lower case functions and m_Members
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam){
    return DefWindowProc(hwnd,uMsg,wParam,lParam);
};

// logging system, immedeiately.


int APIENTRY WinMain(HINSTANCE hInst, HINSTANCE hInstPrev, PSTR cmdline, int cmdshow){
    //setup std output

    AllocConsole();

    FILE* fp;
    freopen_s(&fp,"CONOUT$","w",stdout);
    freopen_s(&fp,"CONOUT$","w",stderr);
    

    WNDCLASS winClass{};
    winClass.lpszClassName = L"automata";
    winClass.hInstance = hInst;
    winClass.lpfnWndProc = WindowProc;

    RegisterClass(&winClass);

   HWND hwnd = CreateWindowEx(0,winClass.lpszClassName,L"automata",WS_OVERLAPPEDWINDOW,CW_USEDEFAULT,CW_USEDEFAULT,CW_USEDEFAULT,CW_USEDEFAULT,
    NULL,NULL,hInst,NULL);


    if(!hwnd){
        std::cerr << "window create failed";
        return -1;
    }

    ShowWindow(hwnd,cmdshow);
    

    FreeConsole();
    return 0;
}