#pragma once
#include "Photo.h"

enum ActionType { ADD, DELETE, UPDATE };

struct Action {
    ActionType type;
    Photo before;
    Photo after;
    int index = 0;
};
