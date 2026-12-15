#include <iostream>
#include <Windows.h>

#include "engine/core/log.h"
#include "engine/core/exception.h"
#include "engine/core/error.h"
#include "engine/platform/win32_window.h"



int main(){
    int width = 720; 
    int height = 560;
    try
    {
        automata::Window window(width, height);
        while(window.run()){
    }
    }
    catch(const automata::Exception& e)
    {
        std::println("{}",e);
        return -1;
    }
    catch(...){
        std::println(std::cerr, "unknown exception");
        return -1;
    };
    return 0;
}

