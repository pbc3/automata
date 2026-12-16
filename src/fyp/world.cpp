#include "world.h"

void World::update(float dt)
{
    // advance simulation by dt...
    for (auto &agent : agents)
    {
        agent.world_pos = agent.world_pos + agent.velocity * dt;
    }
    tick++;
}
