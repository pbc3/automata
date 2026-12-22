#include <Windows.h>
#include <algorithm>
#include <iostream>
#include <mutex>
#include <sysinfoapi.h>
#include <utility>

#include "behaviour_tree.h"
#include "engine/core/error.h"
#include "engine/core/exception.h"
#include "engine/core/log.h"
#include "engine/core/opengl.h"
#include "engine/platform/win32_window.h"

#include "NPC.h"
#include "world.h"

void update_world(World& world, std::vector<BehaviourTree>& behaviour_trees, float dt)
{
    ExecutionContext execution_ctx{world.agents[0], world.tick, dt};
    auto status = behaviour_trees[0].tick(execution_ctx);
    
    world.update(dt);
    std::cout << "status : " << static_cast<int>(status) << "\n";

    std::println(
        "Tick: {:d}, enemy position: {:f},{:f}", world.tick, world.agents[0].world_pos.x, world.agents[0].world_pos.y);
    std::println("simulated time : {:f}", world.tick / 60.f);
};

int main(int argc, char** argv)
{

    World world;
    NPC agent;
    world.tick = 0;
    agent.world_pos = {0, 0};
    agent.velocity = {0, 0};
    agent.acceleration = {25.f, 25.f};
    world.agents.push_back(agent);

    WaitTicks wait3{3};
    BehaviourTree bt;
    MoveTo moveToPos({-5.f, -15.f});
    MoveTo move_2nd({120, 20.f});

    Sequence move_seq;
    move_seq.add_child(&wait3);
    move_seq.add_child(&moveToPos);
    move_seq.add_child(&move_2nd);

    bt.head = &move_seq;


    std::vector<BehaviourTree> behaviour_trees{bt};
    float dt = 1.f / 60.f;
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
            while (true)
            {
                update_world(world, behaviour_trees, dt);
                if (world.tick >= 3600)
                    break;
            }
        }
    }

    catch (const automata::Exception& e)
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
