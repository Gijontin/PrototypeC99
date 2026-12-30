#include "AI_System.h"

//prototype decl.
static void checkHostileAggroRange(World *world, int ID);
static void checkHostileTrackingRange(World *world, int ID);

void AISystem_Update(World *world) {

    //Circle circleCheck;
    uint32_t required = COMP_TRANSFORM | COMP_AI;

    for (int i = 0; i < world->entityHighWaterCount; i++) {

        //GUARD
        if ((world->masks[i] & required) != required) {continue;}

        switch (world->aicomps[i].state){
            case AI_IDLE: {

                if ((world->masks[i] & COMP_HOSTILE) == COMP_HOSTILE) {
                    checkHostileAggroRange(world, i);
                }
                

            }
            break;

            case AI_PATROL: {
                if ((world->masks[i] & COMP_HOSTILE) == COMP_HOSTILE) {
                    checkHostileAggroRange(world, i);
                }
            }
            break;

            case AI_AGGRO: {

                if ((world->masks[i] & COMP_HOSTILE) == COMP_HOSTILE) {
                    checkHostileTrackingRange(world, i);
                }
                
            }
                break;

            default:
                break;
        }

    }
}

//helper functions
static void checkHostileAggroRange(World *world, int ID) {

    world->hostiles[ID].isActive = CheckCollisionCircleRec( //note: hardcoded check for player Entity ID...                
                                        (Vector2){
                                            world->transforms[ID].position.x + (world->transforms[ID].size.x * 0.5f),
                                            world->transforms[ID].position.y - (world->transforms[ID].size.y * 0.5f),
                                        },
                                        world->hostiles[ID].aggroRange,
                                        world->colliders[0].collisionBox
                                    );
    if (world->hostiles[ID].isActive) {
        world->aicomps[ID].target = 0; //note: hardcoded player ID
        world->aicomps[ID].state = AI_AGGRO;
    }
}
static void checkHostileTrackingRange(World *world, int ID) {

    if (!CheckCollisionCircleRec( //note: hardcoded check for player Entity ID...                
            (Vector2){
                world->transforms[ID].position.x + (world->transforms[ID].size.x * 0.5f),
                world->transforms[ID].position.y - (world->transforms[ID].size.y * 0.5f),
            },
            world->hostiles[ID].trackingRange,
            world->colliders[world->aicomps[ID].target].collisionBox
        )) {
            world->aicomps[ID].target = INVALID_ENTITY;
            world->hostiles[ID].isActive = false;
            world->aicomps[ID].state = world->aicomps[ID].defaultState;
        }
}

//debug functions
void debug_AI(World *world) {

    Color colour;
    uint32_t required = COMP_TRANSFORM | COMP_AI | COMP_HOSTILE;

    for (int i = 0; i < world->entityHighWaterCount; i++) {

        //GUARD/SKIP
        if (world->masks[i] & required != required) {continue;}

        if (world->hostiles[i].isActive) {colour =  RED;}
        else {colour = YELLOW;}

        DrawCircleLinesV(
            (Vector2){
                world->transforms[i].position.x + (world->transforms[i].size.x * 0.5f),
                world->transforms[i].position.y - (world->transforms[i].size.y * 0.5f)
            },
            world->hostiles[i].aggroRange,
            colour
        );
        DrawCircleLinesV(
            (Vector2){
                world->transforms[i].position.x + (world->transforms[i].size.x * 0.5f),
                world->transforms[i].position.y - (world->transforms[i].size.y * 0.5f)
            },
            world->hostiles[i].trackingRange,
            colour
        );
    }
}