#include <format>
#include <string_view>
#include <print>
#include <source_location>


namespace automata::log{
    enum class LogLevel{
        INFO, WARNING, ERR
    };

    void write(LogLevel level, std::string_view message,const std::source_location location){
        // for now, write a format string into the function (info,warn,error) itself.
        switch(level){
            case LogLevel::INFO:{
                std::println("INFO: {:s}", message);
                break;
            }

            case LogLevel::WARNING:{
                std::println("WARNING: {:s}, generated at line: {:d}, inside function: {:s}, in file: {:s}",message,location.line(),location.function_name(),
                location.file_name());
                break;
            }

            case LogLevel::ERR:{
                std::println("ERROR: {:s}, generated at line: {:d}, inside function: {:s}, in file: {:s}",message,location.line(),location.function_name(),
                location.file_name());
                break;
            }
        }
    }

    void info(std::string_view message, const std::source_location location =
        std::source_location::current()){
            write(LogLevel::INFO,message,location);
    };

    void warn(std::string_view message, const std::source_location location =
        std::source_location::current()){
            write(LogLevel::WARNING,message,location);
    };

    void error(std::string_view message, const std::source_location location =
        std::source_location::current()){
            write(LogLevel::ERR,message,location);
    };

};