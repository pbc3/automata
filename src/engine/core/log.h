#pragma once

#include <format>
#include <string_view>
#include <print>
#include <source_location>


namespace automata::log{
    enum class LogLevel{
        INFO, WARNING, ERR
    };
    void write(LogLevel level, std::string_view message,const std::source_location location);
    void info(std::string_view message, const std::source_location location =
        std::source_location::current());
    void warn(std::string_view message, const std::source_location location =
        std::source_location::current());
        void error(std::string_view message, const std::source_location location =
            std::source_location::current());

}; 