
#pragma once

#include <stacktrace>
#include <stdexcept>
#include <format>

namespace automata{
    struct Exception : public std::runtime_error{

        std::stacktrace trace;

        Exception(const std::string& what);
        std::string stacktrace() const;
    };
}
    template<>
    struct std::formatter<automata::Exception>{
        constexpr auto parse(std::format_parse_context& ctx){
            return ctx.begin();
        }

        auto format(const automata::Exception& obj, std::format_context& ctx) const{
            return std::format_to(ctx.out(), "{},\n{}", obj.what(), obj.stacktrace());
        }
    };