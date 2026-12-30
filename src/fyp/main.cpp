#include <Windows.h>
#include <algorithm>
#include <gl/gl.h>
#include <iostream>
#include <mutex>
#include <sysinfoapi.h>
#include <utility>

#include "behaviour_tree.h"
#include "engine/core/error.h"
#include "engine/core/exception.h"
#include "engine/core/log.h"
#include "engine/core/opengl.h"
#include "engine/core/shader.h"
#include "engine/platform/win32_window.h"

#include "NPC.h"
#include "opengl/glext.h"
#include "world.h"

void update_world(World& world, std::vector<BehaviourTree>& behaviour_trees, float dt)
{
    ExecutionContext execution_ctx{world.agents[0], world.tick, dt};
    auto status = behaviour_trees[0].tick(execution_ctx);
    if(status == BTStatus::SUCCESS){behaviour_trees[0].head->reset();}
    world.update(dt);
    std::cout << "status : " << to_string(status) << "\n";

    std::println(
        "Tick: {:d}, enemy position: {:f},{:f}", world.tick, world.agents[0].world_pos.x, world.agents[0].world_pos.y);
    std::println("simulated time : {:f}", world.tick / 60.f);
};

std::uint32_t compile_shader(const char* shader_src, GLenum shader_type){
    std::uint32_t shader;
    shader = glCreateShader(shader_type);
    glShaderSource(shader,1,&shader_src,NULL);
    glCompileShader(shader);
    GLint compiled;
    glGetShaderiv(shader,GL_COMPILE_STATUS,&compiled);
    const char* type; 
    if(shader_type == GL_FRAGMENT_SHADER){
        type = "Fragment";
    }
    else if(shader_type == GL_VERTEX_SHADER){
        type = "Vertex";
    }
    automata::ensure(compiled == GL_TRUE, "Failed to compile {:s} shader",type);
    automata::log::info(std::format("{:s} Shader compiled with status : {:s}",type, compiled == GL_TRUE ? "GL_TRUE" : "GL_FALSE"));
    return shader;
}

struct Vertex{
    automata::Vec3 pos;
    automata::Vec3 colour;
};


int main(int argc, char** argv)
{
    bool headless = false;
    if (argc >= 2 && std::strcmp(argv[1], "--headless") == 0)
    {
        headless = true;
    }

    int width = 720;
    int height = 560;


    World world;
    NPC agent;
    world.tick = 0;
    agent.world_pos = {0, 0};
    agent.velocity = {0, 0};
    agent.acceleration = {25.f, 25.f};
    world.agents.push_back(agent);

    WaitTicks wait3{3};
    BehaviourTree bt;
    MoveTo moveToPos({-5.f, -6.f});
    MoveTo move_2nd({0.f, 0.f});

    Sequence move_seq;
    // move_seq.add_child(&wait3);
    move_seq.add_child(&moveToPos);
    move_seq.add_child(&move_2nd);
    WaitTicks wait(3);

    Sequence sequence;
    sequence.add_child(&wait);
    sequence.add_child(&move_2nd);
    sequence.add_child(&moveToPos);
    bt.head = &sequence;


    std::vector<BehaviourTree> behaviour_trees{bt};
    float dt = 1.f / 60.f;
    // bt.head = ;


    // static constexpr auto vert_path = R"(shaders/vertex_shader.glsl)";
    // static constexpr auto frag_path = R"(shaders/fragment_shader.glsl)";
    static constexpr auto vertex_src = R"(
        #version 460 core
        layout(location = 0) in vec3 position;
        layout(location = 1) in vec3 colour;

        out vec3 vert_colour;

        void main(){
            gl_Position = vec4(position, 1.0);
            vert_colour = colour;
        }
    )";

    static constexpr auto fragment_src = R"(
        #version 460 core
        in vec3 vert_colour;
        out vec4 fragment_colour;
        void main(){
            fragment_colour = vec4(vert_colour,1.0f);
        }
    )";


    try
    {
        // resolving functions happens inside window constructor for now, dont use any opengl funcs before
        automata::Window window(width, height);
        automata::Shader vertex_shader(vertex_src, automata::ShaderType::VERTEX);
        automata::Shader fragment_shader(fragment_src,automata::ShaderType::FRAGMENT);

        std::uint32_t shader_program;
        shader_program = glCreateProgram();

        glAttachShader(shader_program,vertex_shader.m_Handle);
        glAttachShader(shader_program,fragment_shader.m_Handle);
        glLinkProgram(shader_program);

        int success;
        glGetProgramiv(shader_program,GL_LINK_STATUS,&success);
        automata::ensure(success == GL_TRUE, "Failed to link program");



        Vertex quad3 = {{-0.5f,-0.5f,0.0f},{1.0f,0.0f,0.0f}};
        Vertex quad4 = { {0.5f,-0.5f,0.0f},{0.0f,1.0f,0.0f}};
        Vertex top = {{0.0f,0.5f,0.0f},{0.0f,.0f,1.0f}};
        Vertex tri[] = {quad3,quad4,top};


        std::uint32_t VAO;
        glGenVertexArrays(1,&VAO);
        glBindVertexArray(VAO);

        std::uint32_t VBO;
        // explain this
        glGenBuffers(1,&VBO);
        glBindBuffer(GL_ARRAY_BUFFER,VBO);
        glBufferData(GL_ARRAY_BUFFER,sizeof(tri),tri,GL_STATIC_DRAW);
        // position
        glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,sizeof(Vertex),(void*)offsetof(Vertex,pos));
        // colour
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE,sizeof(Vertex), (void*)offsetof(Vertex,colour));

        glEnableVertexAttribArray(1);
        glEnableVertexAttribArray(0);
        glUseProgram(shader_program);

        if (!headless)
        {
            
            glClearColor(0.0, 0.0f, 0.0, 1.0f);
            while (window.run())
            {
                // glViewport(0, 0, 800, 600);
                glClear(GL_COLOR_BUFFER_BIT);
                glUseProgram(shader_program);
                glBindVertexArray(VAO);
                glDrawArrays(GL_TRIANGLES,0,3);
                window.swap_buffers();
            }
        }

        else
        {
            // headless sim
            while (true)
            {
                update_world(world, behaviour_trees, dt);
                if (world.tick >= 2500)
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
