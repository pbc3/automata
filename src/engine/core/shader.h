#pragma once
#include "opengl.h"
#include "exception.h"
#include "opengl/glext.h"
#include <string_view>
#include <format>


namespace automata{
enum class ShaderType{
   VERTEX = GL_VERTEX_SHADER,FRAGMENT=GL_FRAGMENT_SHADER,COMPUTE=GL_COMPUTE_SHADER
};
struct Shader{
    std::uint32_t m_Handle;
    ShaderType m_ShaderType;
    Shader(const char* shader_src, ShaderType type);
    GLuint native_type();

};

template<>
struct std::formatter<automata::ShaderType>
    {
        constexpr auto parse(std::format_parse_context& ctx){
            return std::begin(ctx);
        }
        auto format(const automata::ShaderType& type,std::format_context& ctx) const {
            switch (type) {
                case ShaderType::COMPUTE:
                    return std::format_to(ctx.out(), "COMPUTE");

                case ShaderType::FRAGMENT:
                    return std::format_to(ctx.out(), "FRAGMENT");

                case ShaderType::VERTEX:
                    return std::format_to(ctx.out(), "VERTEX");
            }

        throw automata::Exception(std::format("Unknown shader type with value: {}", std::to_underlying(type)));
        return ctx.out();
    }
};
}