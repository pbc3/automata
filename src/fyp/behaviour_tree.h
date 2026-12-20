#pragma once
#include "engine/core/error.h"
#include <vector>
#include <iostream>

enum class BTStatus
{
    INVALID, // meaning hasnt started yet?
    RUNNING,
    FAILURE,
    SUCCESS
};

// for now, a node should manage its own lifecycle within tick.
struct Node{

    BTStatus m_Status;

    // update = node specific behaviour
    virtual BTStatus update() = 0;
    virtual void on_enter(){};
    virtual void on_exit(BTStatus status){};
    // tick - manages lifecycle of a node, abstracted from specific behaviour.
    BTStatus tick();
};




struct Action : Node{};
struct WaitTicks : Action{
    virtual void on_enter() override;
    virtual void on_exit(BTStatus status) override;

    int m_WaitTicks;
    int m_CurrentCount;
    WaitTicks(int waitNTicks) : m_WaitTicks(waitNTicks), m_CurrentCount(0) {};
    virtual BTStatus update() override{
        std::cout << "tick :" << m_CurrentCount << "\n";
        if(m_CurrentCount == m_WaitTicks){
            return BTStatus::SUCCESS;
        }
        m_CurrentCount++;
        return BTStatus::RUNNING;
    }
};
struct Composite : Node{
    std::vector<Node*> children;
    virtual void add_child(Node* child);
    virtual void remove_child();
    virtual void clear_children();
};

struct Sequence : Composite{

};
struct Selector : Composite{

};

struct Decorator : Node{

};
struct BehaviourTree
{
    Node* head;

    BTStatus tick(){
        return head->tick();
    }

};

