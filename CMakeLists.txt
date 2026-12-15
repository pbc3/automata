cmake_minimum_required(VERSION 3.22)

project(automata LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(automata
    src/fyp/main.cpp
    src/engine/core/exception.cpp
)

if(MSVC)
    target_compile_options(automata PRIVATE
        /W4
        /we4715
    )
else()
    target_compile_options(automata PRIVATE
        -Wall
        -Wextra
        -Wpedantic
        -Werror=return-type
    )
endif()

target_compile_definitions(automata PRIVATE
    UNICODE
    _UNICODE
    NOMINMAX
    WIN32_LEAN_AND_MEAN
)

target_link_libraries(automata PRIVATE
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