#pragma once
#include "engine/math/Vec.h"
using Vec2 = automata::Vec2;

struct NPC
{
    Vec2 world_pos;
    Vec2 velocity;
    Vec2 acceleration;
};
