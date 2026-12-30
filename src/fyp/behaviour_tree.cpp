#include "behaviour_tree.h"
#include "NPC.h"

BTStatus Node::tick(ExecutionContext& execution_ctx)
{
    // if aborted - dont run
    if (m_Status == BTStatus::ABORTED)
    {
        // on_exit(BTStatus::ABORTED);
        automata::log::info("Node is aborted");
        return m_Status;
    }
    if(m_Status == BTStatus::SUCCESS || m_Status == BTStatus::FAILURE){
        return m_Status;
    }
    // if invalid, call on enter...?
    if (m_Status == BTStatus::INVALID)
    {
        on_enter(execution_ctx);
    }
    m_Status = update(execution_ctx);
    automata::ensure(m_Status != BTStatus::INVALID, "Status is invalid after setting?");
    // predicate - status will now never be invalid, so only checking for terminations
    if (m_Status != BTStatus::RUNNING)
    {
        on_exit(m_Status, execution_ctx);
    }
    return m_Status;
}

void WaitTicks::on_enter(ExecutionContext& execution_ctx)
{
    m_CurrentCount = 0;
    std::cout << "entererd waittick" << "\n";
}
void WaitTicks::on_exit(BTStatus status, ExecutionContext& execution_ctx)
{
    std::cout << "exited waitticks";
}
BTStatus WaitTicks::update(ExecutionContext& execution_ctx)
{
    if (m_CurrentCount == m_WaitTicks)
    {
        return BTStatus::SUCCESS;
    }
    m_CurrentCount++;
    return BTStatus::RUNNING;
}



MoveTo::MoveTo(automata::Vec2 goal_pos)
    : m_GoalPos(goal_pos) {};
BTStatus MoveTo::update(ExecutionContext& execution_ctx)
{
    if (execution_ctx.agent.world_pos.distance(m_GoalPos) <= PATHFINDING_DISTANCE_THRESHOLD)
    {
        automata::log::info("Arrived at goal position");
        return BTStatus::SUCCESS;
    }
    Vec2 to_target = m_GoalPos - execution_ctx.agent.world_pos;
    Vec2 dir = to_target.normalised();
    execution_ctx.agent.acceleration = dir * 10.f; // fixed accel
    execution_ctx.agent.velocity += execution_ctx.agent.acceleration * execution_ctx.dt;
    // execution_ctx.agent.world_pos +=  execution_ctx.agent.velocity  * execution_ctx.dt;
    return BTStatus::RUNNING;
}

void MoveTo::on_enter(ExecutionContext& ctx){
    automata::log::info(std::format("Entered Move to, our goal is {:f},{:f}", m_GoalPos.x,m_GoalPos.y));
}
void MoveTo::on_exit(BTStatus status, ExecutionContext& ctx)
{
    // ctx.agent.acceleration = {};
    automata::log::info(std::format("Exited Move to, reached our goal of {:f},{:f}", m_GoalPos.x,m_GoalPos.y));
    ctx.agent.velocity = {};
}

void Composite::add_child(Node* child)
{
    m_Children.push_back(child);
}

void Composite::on_reset(){
    for(auto* child : m_Children){
        child->reset();
    }
}
void Composite::remove_child() {
    //
};
void Composite::clear_children()
{
    m_Children.clear();
};

void Composite::on_abort(ExecutionContext& execution_ctx){
    for(auto* child : m_Children){
        child->abort(execution_ctx);
    }
}
void Sequence::on_enter(ExecutionContext& execution_ctx)
{
    
}
BTStatus Sequence::update(ExecutionContext& execution_ctx)
{
    std::cout << "current child : " << m_CurrentChildIdx << "\n";
    if(m_CurrentChildIdx >= m_Children.size()){
        // children all returned success in this case, so the sequence completed successfully
        return BTStatus::SUCCESS;
    }
    // run the current child until its terminated
    auto child_status = m_Children[m_CurrentChildIdx]->tick(execution_ctx);
    switch(child_status){
        case BTStatus::SUCCESS:{
            m_CurrentChildIdx++;
            if(m_CurrentChildIdx >= m_Children.size()){
                return BTStatus::SUCCESS;
            }
            return BTStatus::RUNNING;
        }
        case BTStatus::FAILURE:{
            return BTStatus::FAILURE;
        }
        case BTStatus::RUNNING:{
            return BTStatus::RUNNING;
        }
        case BTStatus::ABORTED:{
            return BTStatus::ABORTED;
        }
    }
    return child_status;
}

void Sequence::on_exit(BTStatus status, ExecutionContext& execution_ctx)
{
    m_CurrentChildIdx = 0;
}
