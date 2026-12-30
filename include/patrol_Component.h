#ifndef PATROL_COMPONENT_H
#define PATROL_COMPONENT_H

#include "raylib.h"

typedef struct patrol_Component {
    Vector2 startPosition;
    Vector2 endPosition;
    Vector2 currentDestination;
    float cooldownTimer;
} patrol_Component;

#endif