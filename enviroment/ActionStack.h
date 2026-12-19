#pragma once
#include "ActionNode.h"

class ActionStack {
private:
    ActionNode* top;
public:
    ActionStack();
    bool isEmpty();
    void push(const Action& a);
    Action pop();
    void clear();
    ~ActionStack();
};
