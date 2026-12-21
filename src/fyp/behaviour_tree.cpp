#include "behaviour_tree.h"
#include "NPC.h"


BTStatus Node::tick(ExecutionContext& execution_ctx){
    if(m_Status == BTStatus::INVALID){
        on_enter(execution_ctx);
    }
    m_Status = update(execution_ctx);
    automata::ensure(m_Status != BTStatus::INVALID, "Status is invalid after setting?");
    //predicate - status will now never be invalid, so only checking for terminations
    if(m_Status != BTStatus::RUNNING){
        on_exit(m_Status, execution_ctx);
    }
    return m_Status;
}

void WaitTicks::on_enter(ExecutionContext& execution_ctx) {
    m_CurrentCount = 0;
    std::cout << "entererd waittick" << "\n";
}
 void WaitTicks::on_exit(BTStatus status,ExecutionContext& execution_ctx) {
    std::cout << "exited waitticks";
}
BTStatus WaitTicks::update(ExecutionContext& execution_ctx){
    if(m_CurrentCount == m_WaitTicks){
        return BTStatus::SUCCESS;
    }
    m_CurrentCount++;
    return BTStatus::RUNNING;
}


MoveTo::MoveTo(automata::Vec2 goal_pos) : m_GoalPos(goal_pos) {};
BTStatus MoveTo::update(ExecutionContext& execution_ctx){
    if(execution_ctx.agent.world_pos >= m_GoalPos){
        return BTStatus::SUCCESS;
    }
    Vec2 to_target = m_GoalPos - execution_ctx.agent.world_pos;
    Vec2 dir = to_target.normalised();
    execution_ctx.agent.acceleration += dir * 10.f; // fixed accel
    execution_ctx.agent.velocity +=  execution_ctx.agent.acceleration * execution_ctx.dt;
    execution_ctx.agent.world_pos +=  execution_ctx.agent.velocity  * execution_ctx.dt;
    return BTStatus::RUNNING;
}   