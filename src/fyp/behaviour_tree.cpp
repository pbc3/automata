#include "behaviour_tree.h"


BTStatus Node::tick(){
    if(m_Status == BTStatus::INVALID){
        on_enter();
    }
    m_Status = update();
    automata::ensure(m_Status != BTStatus::INVALID, "Status is invalid after setting?");
    //predicate - status will now never be invalid, so only checking for terminations
    if(m_Status != BTStatus::RUNNING){
        on_exit(m_Status);
    }
    return m_Status;
}

void WaitTicks::on_enter() {
    std::cout << "entererd waittick" << "\n";
}
 void WaitTicks::on_exit(BTStatus status) {
    std::cout << "exited waitticks";
}