#include <stdio.h>
#include "activation_System.h"

static Entity ActivationRequests[10];
static int activationCount = 0;

void activation_request(Entity userID) {
    if (activationCount < 10) {
        ActivationRequests[activationCount++] = userID;
    }
}

void activation_Updater(World *world){
    if (activationCount < 1) {return;}

    /*
    Need to decide how I wanna do this system, leaning towards a pulse from player input that activates valid (nearby collisions) and puts them into a list that gets sent
    to the resolve System which should (in most cases) trigger their function pointer and then give 'em the COMP_DEAD mask....
    */

    for (int i = 0; i < world->entityHighWaterCount; i++) {

        if ((world->masks[i] & COMP_ACTIVATION) != COMP_ACTIVATION) {continue;}
        if (!world->activates[i].canActivate) {continue;}

        for (int j = 0; j < activationCount; j++) {

            Entity requestID = ActivationRequests[j];
            //GUARD
            if (i == requestID) {continue;}

            //do a collision check with requestingEntities >> if entity within area then put activation-entity into a list that gets forwarded to resolve_Updater
            if (CheckCollisionCircleRec(world->activates[i].activationField.center, world->activates[i].activationField.radiusSize, world->colliders[requestID].collisionBox)) {
                //printf("entity nr: %d gits put in da list\n", i); //peak debug practice

                if (world->activationResolveCounter < MAX_ENTITIES * 2) {
                    world->activePair[world->activationResolveCounter++] = (activationPair) {
                        .self = i,
                        .activator = requestID,
                    };
                }
            } 
        }

    }
    //reset 
    activationCount = 0;
}