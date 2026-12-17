#ifndef ACTIVATION_COMPONENT_H
#define ACTIVATION_COMPONENT_H

#include "raylib.h"
#include "shapes.h"

typedef void (*ActivationFn)(World *world, Entity self, Entity user);
    /*
    Need to decide how I wanna do this system, leaning towards a pulse from player input that activates valid (nearby collisions) and puts them into a list that gets sent
    to the resolve System which should (in most cases) trigger their function pointer and then give 'em the COMP_DEAD mask....
    */
typedef struct activation_Component {
    Circle activationField;
    // bool hasBeenActivated;
    bool isActivated;
    bool canActivate; //mostly used to 'turn off' the entity from getting checked again by an activation-pulse (ex: opened chest can not be activated again ergo, canActivate set on false on use)
    ActivationFn function; //so the trick to "dynamically any paramter" would to pack this data as a struct
} activation_Component;

#endif