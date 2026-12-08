#include "speedBuff_System.h"


void speedBuffSystem_Update(World *world){

    float dt = GetFrameTime(); //avoid repeated calls evne if small

    uint32_t required = COMP_SPEEDBUFF | COMP_MOVEMENT;

    for (int i = 0; i < world->entityHighWaterCount; i++) {

        if ((world->masks[i] & required) != required) {continue;}

        world->speedbuffs[i].remainingDuration -= dt;

        if (world->speedbuffs[i].remainingDuration <= 0.0f) {
            //de-append specific comp-mask
            world->masks[i] &= ~COMP_SPEEDBUFF;
        }
    }
}