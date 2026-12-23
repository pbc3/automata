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

        if (m_Status == BTStatus::RUNNING)
        {
            on_exit(BTStatus::ABORTED, execution_ctx);
            m_Status = BTStatus::ABORTED;
        }
    }
    void reset()
    {
        automata::ensure(m_Status != BTStatus::RUNNING, "status is running during a attempted reset");
        m_Status = BTStatus::INVALID;
    }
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
