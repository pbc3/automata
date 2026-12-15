#include "exception.h"



    namespace automata{
        Exception::Exception(const std::string& what) : std::runtime_error(what), trace(std::stacktrace::current(1)) {};

        std::string Exception::stacktrace() const{
            return std::to_string(trace);
        }
    }

