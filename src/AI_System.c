#include "AI_System.h"
#include "dev_Tools.h"

#include <math.h>

//prototype decl.
static void checkHostileAggroRange(World *world, int ID);
static void checkHostileTrackingRange(World *world, int ID);
static void debug_AI_DrawDetectionCone(World *world, int id, Color color);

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

    //aggro range
        DrawCircleLinesV(
            (Vector2){
                world->transforms[i].position.x + (world->transforms[i].size.x * 0.5f),
                world->transforms[i].position.y - (world->transforms[i].size.y * 0.5f)
            },
            world->hostiles[i].aggroRange,
            colour
        );

    //tracking range
        DrawCircleLinesV(
            (Vector2){
                world->transforms[i].position.x + (world->transforms[i].size.x * 0.5f),
                world->transforms[i].position.y - (world->transforms[i].size.y * 0.5f)
            },
            world->hostiles[i].trackingRange,
            colour
        );

        debug_AI_DrawDetectionCone(world, i, colour);
    }
}
static void debug_AI_DrawDetectionCone(World *world, int id, Color color) {

    static float degreesPerRadian = 180 / PI;

    //getting the middle of a 90-degree cone viewfield based on which direction(x/y) entity is looking in. Ex: straight right = (Vector2){1, 0} = 45 degrees... in Raylib's rotation variable
    // but splitting a 90degree cone in the middle of a complete right facing angle would need to have a rotation of around 57 degrees to form this shape -ish: <
    
    //So, this gives you the angle for centering a 90 degree cone, when facing right it should correspond to roughly 57 degree angle...
    float coneCenterAngleDegrees = atan2f(world->movements[id].direction.y, world->movements[id].direction.x) * degreesPerRadian; //remember y THEN x when it's atan2...

    DrawCircleSectorLines(
        dt_GetCenterV2(world, id),      //Center position (duh)
        world->hostiles[id].aggroRange, //Cone length
        coneCenterAngleDegrees - 45.0f, //"your" LEFT field of view limit cuz 45 degrees is half of a 90 degree cone, duh...
        coneCenterAngleDegrees + 45.0f, //"your" RIGHT field of view limit...
        0,                              //tunes how fine grained the curve between left and right field, 0 = auto, low value = tomb raider 1 boba...
        color
    );
}