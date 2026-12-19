#pragma once
#include "Action.h"

class ActionNode {
public:
    Action data;
    ActionNode* next;
    ActionNode(const Action& a);
};
