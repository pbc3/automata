#pragma once
#include "NPC.h"
#include "engine/core/error.h"
#include "engine/core/log.h"
#include "engine/math/Vec.h"
#include <iostream>
#include <vector>

constexpr float PATHFINDING_DISTANCE_THRESHOLD = 0.5f;

enum class BTStatus
{
    INVALID = 0, // meaning hasnt started yet?
    RUNNING = 1,
    FAILURE = 2,
    SUCCESS = 3,
    ABORTED = 4
};

constexpr std::string_view to_string(BTStatus status) noexcept
{
    switch (status)
    {
        case BTStatus::INVALID: return "INVALID";
        case BTStatus::RUNNING: return "RUNNING";
        case BTStatus::FAILURE: return "FAILURE";
        case BTStatus::SUCCESS: return "SUCCESS";
        case BTStatus::ABORTED: return "ABORTED";
    }
    return "UNKNOWN";
}

struct ExecutionContext
{
    NPC& agent;
    std::uint64_t m_CurrentWorldTick;
    float dt = 1.f / 60.f;
};

// for now, a node should manage its own lifecycle within tick.
struct Node
{
    BTStatus m_Status = BTStatus::INVALID;
    // update = node specific behaviour
    virtual BTStatus update(ExecutionContext& execution_ctx) = 0;
    virtual void on_enter(ExecutionContext& execution_ctx) {};
    virtual void on_exit(BTStatus status, ExecutionContext& execution_ctx) {};
    virtual ~Node() {};
    void abort(ExecutionContext& execution_ctx)
    {
        if (m_Status == BTStatus::ABORTED)
        {
            return;
        }
        on_abort(execution_ctx);
        on_exit(BTStatus::ABORTED, execution_ctx);
        m_Status = BTStatus::ABORTED;
    }
    virtual void on_abort(ExecutionContext& execution_ctx){};
    void reset()
    {
        automata::ensure(m_Status != BTStatus::RUNNING, "status is running during a attempted reset");
        on_reset();
        m_Status = BTStatus::INVALID;
    }
    virtual void on_reset(){};
    
    // tick - manages lifecycle of a node, abstracted from specific behaviour.
    BTStatus tick(ExecutionContext& execution_ctx);
};

struct Action : Node
{
};
struct MoveTo : Action
{
    automata::Vec2 m_GoalPos;
    virtual void on_enter(ExecutionContext& execution_ctx) override;
    virtual void on_exit(BTStatus status, ExecutionContext& execution_ctx) override;
    virtual BTStatus update(ExecutionContext& execution_ctx) override;
    MoveTo(automata::Vec2 goal_pos);
};
struct WaitTicks : Action
{
    virtual void on_enter(ExecutionContext& execution_ctx) override;
    virtual void on_exit(BTStatus status, ExecutionContext& execution_ctx) override;
    virtual BTStatus update(ExecutionContext& execution_ctx) override;

    int m_WaitTicks;
    int m_CurrentCount;
    WaitTicks(int waitNTicks)
        : m_WaitTicks(waitNTicks)
        , m_CurrentCount(0) {};
};
struct Composite : Node
{
    std::vector<Node*> m_Children;
    virtual void add_child(Node* child);
    virtual void remove_child();
    virtual void clear_children();
    virtual void on_reset();
    void on_abort(ExecutionContext& execution_ctx);
};

struct Sequence : Composite
{
    int m_CurrentChildIdx=0;
    virtual BTStatus update(ExecutionContext& execution_ctx) override;
    virtual void on_enter(ExecutionContext& execution_ctx) override;
    virtual void on_exit(BTStatus status, ExecutionContext& execution_ctx) override;
};
struct Selector : Composite
{
};

struct Decorator : Node
{
};
struct BehaviourTree
{
    Node* head;

    BTStatus tick(ExecutionContext& execution_ctx)
    {
        return head->tick(execution_ctx);
    }
};
