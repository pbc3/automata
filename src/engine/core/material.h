#pragma once
#include "opengl.h"
#include "engine/math/Vec.h"
using Vec3 = automata::Vec3;
using Vec4 = automata::Vec4;


namespace automata{
    struct Material{
        Vec4 base_colour;
        float metallic;
        float roughness;
        Vec3 emissive;
        /*
        Texture* colour;        
        */
    };
}