#pragma once
#include "Photo.h"

class PhotoNode {
public:
    Photo data;
    PhotoNode* prev;
    PhotoNode* next;

    PhotoNode(const Photo& p);
};
