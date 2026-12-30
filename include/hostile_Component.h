#ifndef HOSTILE_COMPONENT_H
#define HOSTILE_COMPONENT_H

#include "raylib.h"

typedef struct hostile_Component {
    
    bool isActive;
    //use the floats for the radius of a Circle...
    float aggroRange;
    float trackingRange; //keep bigger than aggroRange to keep the lock-on a bit longer, also avoids the logic from freaking out between the two if aggro drops
    float attackRange;

} hostile_Component;

#endif