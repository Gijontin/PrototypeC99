#ifndef AI_COMPONENT_H
#define AI_COMPONENT_H

#include <stdint.h>
#include "raylib.h"

typedef enum AI_STATE {
    AI_IDLE,
    AI_PATROL,
    AI_AGGRO,
} AI_STATE;

typedef struct AI_Component {
    
    AI_STATE state;
    AI_STATE defaultState;

    float stateTimer; //ie cooldown before switching state & such...

    uint32_t target; //friendly as well as hostile target decisions towards an Entity ID...

} AI_Component;

#endif