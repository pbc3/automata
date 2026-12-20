#include <Windows.h>
#include <iostream>
#include <mutex>
#include <sysinfoapi.h>
#include <utility>
#include <algorithm>

#include "engine/core/opengl.h"
#include "engine/core/error.h"
#include "engine/core/exception.h"
#include "engine/core/log.h"
#include "engine/platform/win32_window.h"
#include "behaviour_tree.h"

#include "NPC.h"
#include "world.h"

bool run_headless()
{
    World world;
    NPC agent;
    world.tick = 0;
    agent.world_pos = {0, 0};
    agent.velocity = {120, 0};
    world.agents.push_back(agent);

    float dt = 1.f / 60.f;
    while (world.tick <= 120)
    {
        world.update(dt);
        std::println(
            "Tick: {:d}, enemy position: {:f},{:f}",
            world.tick,
            world.agents[0].world_pos.x,
            world.agents[0].world_pos.y);
        std::println("simulated time : {:f}", world.tick / 60.f);
    }
    return false;
};


BTStatus run_bt(BehaviourTree& bt){
    return bt.tick();
}

int main(int argc, char **argv)
{
    WaitTicks wait3{3};
    BehaviourTree bt;
    bt.head = &wait3;

    // bt.head = ;

    int width = 720;
    int height = 560;

    bool headless = false;
    if (argc >= 2 && std::strcmp(argv[1], "--headless") == 0)
    {
        headless = true;
    }

    try
    {
        if (!headless)
        {
            automata::Window window(width, height);
            glClearColor(0.8, 0.5, 0.4, 1.0f);
            while (window.run())
            {
            // glViewport(0, 0, 800, 600);
                glClear(GL_COLOR_BUFFER_BIT);
                window.swap_buffers();
            }
        }

        else
        {
            // headless sim
            // run_headless();
            while(true){
                auto status = run_bt(bt);
                if(status == BTStatus::SUCCESS || status == BTStatus::FAILURE){
                    break;
                }
            }
        }
    }

    catch (const automata::Exception &e)
    {
        std::println("{}", e);
        return -1;
    }
    catch (...)
    {
        std::println(std::cerr, "unknown exception");
        return -1;
    };
    return 0;
}
