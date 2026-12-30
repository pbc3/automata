#include "shader.h"
#include <gl/gl.h>

namespace automata{

Shader::Shader(const char* shader_src, ShaderType type) :m_Handle{}, m_ShaderType(type){

    auto native = native_type();
    m_Handle = glCreateShader(native);

    glShaderSource(m_Handle,1,&shader_src,NULL);
    glCompileShader(m_Handle);

    GLint compiled;
    glGetShaderiv(m_Handle,GL_COMPILE_STATUS,&compiled);

    const char* t; 
    if(native == GL_FRAGMENT_SHADER){
        t = "Fragment";
    }
    else if(native == GL_VERTEX_SHADER){
        t = "Vertex";
    }

    automata::log::info(std::format("{:s} Shader compiled with status : {:s}",t, compiled == GL_TRUE ? "GL_TRUE" : "GL_FALSE"));
    automata::ensure(compiled == GL_TRUE, "Failed to compile {:s} shader",type);
}

GLuint Shader::native_type(){
    return std::to_underlying(m_ShaderType);
}
}