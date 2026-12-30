cmake_minimum_required(VERSION 3.22)

project(automata LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(automata
    src/fyp/main.cpp
    src/engine/core/exception.cpp
    src/engine/core/log.cpp
    src/engine/platform/win32_window.cpp
    src/fyp/world.cpp
    src/fyp/behaviour_tree.cpp
    src/engine/core/opengl.h
    src/engine/core/shader.cpp
    src/engine/core/material.cpp
)

target_include_directories(automata PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    target_compile_options(automata PRIVATE
        /W4
        /clang:-Wshadow
        /clang:-Wshadow-all
        /clang:-Werror=return-type
    )
elseif(MSVC)
    target_compile_options(automata PRIVATE
        /W4
        /we4715
    )
else()
    target_compile_options(automata PRIVATE
        -Wall
        -Wextra
        -Wpedantic
        -Wshadow
        -Wshadow-all
        -Werror=return-type
    )
endif()

target_compile_definitions(automata PRIVATE
    UNICODE
    _UNICODE
    NOMINMAX
    WIN32_LEAN_AND_MEAN
)

target_include_directories(automata PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/external)

target_link_libraries(automata PRIVATE
    opengl32
    d3d12
    dxgi
    dxguid
    user32
    gdi32
)

add_custom_target(run
    COMMAND $<TARGET_FILE:automata>
    DEPENDS automata
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
    USES_TERMINAL
)

add_custom_target(run_headless
    COMMAND $<TARGET_FILE:automata> --headless
    DEPENDS automata
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
    USES_TERMINAL
)
