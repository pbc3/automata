#pragma once

#include <format>
#include <print>
#include <source_location>
#include <string_view>

namespace automata::log
{
enum class LogLevel
{
    INFO,
    WARNING,
    ERR
};
void write(LogLevel level, std::string_view message, const std::source_location location);
void info(std::string_view message, const std::source_location location = std::source_location::current());
void warn(std::string_view message, const std::source_location location = std::source_location::current());
void error(std::string_view message, const std::source_location location = std::source_location::current());

};
