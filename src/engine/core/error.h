#pragma once

#include "exception.h"
#include <format>
#include <string_view>


namespace automata{
    template <class ... Args>
    void ensure(bool predicate, std::string_view msg, Args&& ... args){
        if(!predicate){
        throw Exception(std::vformat(msg,std::make_format_args(args...)));
        }
    }
}