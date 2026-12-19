#include "ActionNode.h"

ActionNode::ActionNode(const Action& a) {
    data = a;
    next = nullptr;
}
