#include "PhotoNode.h"

PhotoNode::PhotoNode(const Photo& p)
    : data(p), prev(nullptr), next(nullptr) {}
