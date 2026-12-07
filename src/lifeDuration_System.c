#include "lifeDuration_System.h"

void lifeDurationSystem_Update(World *world){
    for (int i = 0; i < MAX_ENTITIES; i++) {
        //guard
        if ((world->masks[i] & COMP_LIFEDURATION) != COMP_LIFEDURATION) {continue;}

        world->lifedurs[i].remainingDuration -= GetFrameTime();

        if ( world->lifedurs[i].remainingDuration <=  0.0f) {
            world->masks[i] = COMP_NONE;
        }  
    }
}