
#pragma once
#include <vector>
#include "NPC.h"
#include "engine/core/log.h"


struct World{
    std::uint64_t tick = 0ul;
    std::vector<NPC> agents;
    void update(float dt);
};