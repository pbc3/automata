#pragma once

#include "Windows.h"
#include "engine/core/error.h"
#include "engine/core/log.h"
#include "gl/GL.h"

#include "../external/opengl/glext.h"
#include "../external/opengl/wglext.h"
#include <gl/gl.h>

#pragma once

// add new funcs
#define FOR_OGL_FUNC(DO) \
    DO(PFNGLCREATESHADERPROC, glCreateShader) \
    DO(PFNGLSHADERSOURCEPROC,glShaderSource) \
    DO(PFNGLCOMPILESHADERPROC,glCompileShader) \
    DO(PFNGLDELETESHADERPROC,glDeleteShader) \
    DO(PFNGLGETSHADERIVPROC,glGetShaderiv) \
    DO(PFNGLCREATEPROGRAMPROC,glCreateProgram) \
    DO(PFNGLATTACHSHADERPROC,glAttachShader) \
    DO(PFNGLLINKPROGRAMPROC,glLinkProgram) \
    DO(PFNGLGETPROGRAMIVPROC,glGetProgramiv) \
    DO(PFNGLGENVERTEXARRAYSPROC,glGenVertexArrays) \
    DO(PFNGLGENBUFFERSPROC, glGenBuffers) \
    DO(PFNGLBINDBUFFERPROC,glBindBuffer) \
    DO(PFNGLBUFFERDATAPROC,glBufferData) \
    DO(PFNGLVERTEXATTRIBPOINTERPROC,glVertexAttribPointer) \
    DO(PFNGLENABLEVERTEXATTRIBARRAYPROC, glEnableVertexAttribArray) \
    DO(PFNGLUSEPROGRAMPROC,glUseProgram) \
    DO(PFNGLBINDVERTEXARRAYPROC,glBindVertexArray) \




#define DO_DEFINE(TYPE, NAME) inline TYPE NAME = nullptr;
FOR_OGL_FUNC(DO_DEFINE)
#undef DO_DEFINE
