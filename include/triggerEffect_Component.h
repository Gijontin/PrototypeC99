#ifndef TRIGGEREFFECT_COMPONENT_H
#define TRIGGEREFFECT_COMPONENT_H

#include "raylib.h"

//forward declarations
typedef struct World World;     // ("world.h")    
typedef uint32_t Entity; // ("world.h")

typedef struct {
    void (*triggerCallback)(World *world, Entity self, Entity other);
    Sound *soundEffect;
} triggerEffect_Component;

#endif