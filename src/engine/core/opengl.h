#pragma once

#include "Windows.h"
#include "gl/GL.h"
#include "engine/core/error.h"
#include "engine/core/log.h"

#include "../external/opengl/glext.h"
#include "../external/opengl/wglext.h"

#pragma once

// add new funcs
#define FOR_OGL_FUNC(DO) \
    DO(PFNGLCREATESHADERPROC, glCreateShader)

#define DO_DEFINE(TYPE, NAME) inline TYPE NAME = nullptr;
FOR_OGL_FUNC(DO_DEFINE)
#undef DO_DEFINE