#include <vector>
#include "NPC.h"

struct World{
    // float tick; ?
    std::vector<NPC> agents;
    void update(float dt);
};