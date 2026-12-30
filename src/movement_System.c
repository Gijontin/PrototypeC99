#include <math.h>
#include "movement_System.h"

//Function prototype
static void movement_AITrackingTargetDirection(World *world, int ID);
static void movement_AIPatrol(World *world, int ID, float currentSpeed, float dt);

void movementSystem_Update(World *world, float dt) {
    
    uint32_t required = COMP_MOVEMENT | COMP_TRANSFORM;

    for (uint32_t i = 0; i < world->entityHighWaterCount; i++) {
        if ((world->masks[i] & required) != required) {continue;}
        if (!world->movements[i].canMove) {continue;}

    //ADJUST SPEED FOR IF THERE'S A SPEEDBUFF OR NOT (PRIOR TO APPLYING IT TO X/Y)
        float snapShotCurrentSpeed = world->movements[i].speed;
        if ((world->masks[i] & COMP_SPEEDBUFF) == COMP_SPEEDBUFF) {
            snapShotCurrentSpeed *= world->speedbuffs[i].speedMultiplier;
        }
    
    //AI DIRECTION LOGIC (helper functions)
    if ((world->masks[i] & (COMP_AI | COMP_HOSTILE)) == (COMP_AI | COMP_HOSTILE)) {
        movement_AITrackingTargetDirection(world, i);
        if ((world->masks[i] & COMP_PATROL) == COMP_PATROL) {
            movement_AIPatrol(world, i, snapShotCurrentSpeed, dt);
        }
    }

    // X
        world->movements[i].velocity.x = world->movements[i].direction.x * snapShotCurrentSpeed;
    
    // Y
        //(GRAVITY ON) PLATFORMER MODE 
        if (world->movements[i].gravity > 0.0f) {
            
            //Jump request handling
            if (world->movements[i].wantsToJump && world->movements[i].isGrounded) {
                world->movements[i].isGrounded = false;
                world->movements[i].velocity.y = -world->movements[i].jumpForce;
            }
            
            //takes care of gravity properly applied when walking off edges, especially when not jumping (resolve still enables it so we good to set it to false here)
            world->movements[i].isGrounded = false;  

            //clamp maxFallSpeed to avoid unlimited acceleration whilst in-air
            if (world->movements[i].velocity.y < world->movements[i].maxFallSpeed) {
                world->movements[i].velocity.y += (world->movements[i].gravity * dt);
            } else {
                world->movements[i].velocity.y = world->movements[i].maxFallSpeed;
            }
            world->movements[i].wantsToJump = false;
        } 
        //(GRAVITY OFF) TOP-DOWN MODE 
        else {
            world->movements[i].velocity.y = world->movements[i].direction.y * snapShotCurrentSpeed;
        }

    //Update Position (special rule-checks for player controls and projectiles ...so far)
        if (world->masks[i] & COMP_PLAYER_INPUT) {
        //TL;DR: if you move out of the right side of the screen you show up again on the left and vise versa etc etc... (Awful to read, ik)
            world->transforms[i].position.x += world->movements[i].velocity.x * dt;
            if (world->transforms[i].position.x >= SCREENWIDTH) {world->transforms[i].position.x = 0.0f;}
            else if (world->transforms[i].position.x <= 0.0f) {world->transforms[i].position.x = SCREENWIDTH - 0.30f;}
            world->transforms[i].position.y += world->movements[i].velocity.y * dt;
            if (world->transforms[i].position.y >= SCREENHEIGHT) {world->transforms[i].position.y = 0.0f;}
            else if (world->transforms[i].position.y <= 0.0f) {world->transforms[i].position.y = SCREENHEIGHT + 0.30f;}
        } 
        else if (world->movements[i].isProjectile) {
            float rawX = (world->movements[i].direction.x * world->movements[i].angle.x);
            float rawY = (world->movements[i].direction.y * world->movements[i].angle.y);

            //normaliseringsvärde för hur snabbt projektilen ska flytta sig
            float lengthsqr = (rawX * rawX) + (rawY * rawY);

            if (lengthsqr > 0.00001f) { //undviker att dividera med noll, hört meme:sen men vet inte exakt vad det gör mer än att mest troligt krasha...
                // "In math, multiplying by the inverse of a number gives the exact same result as dividing by that number"
                // ...låtsas inte att jag förstår matten men jag vet att multiplikation tar betydligt mindre compute än division...
                float inverseLength = 1.0f / sqrtf(lengthsqr);

                world->movements[i].velocity.x = (rawX * inverseLength) * world->movements[i].speed;
                world->movements[i].velocity.y = (rawY * inverseLength) * world->movements[i].speed;
            } else {
                world->movements[i].velocity.x = 0.0f;
                world->movements[i].velocity.y = 0.0f;
            }

            world->transforms[i].position.x += world->movements[i].velocity.x * dt;
            world->transforms[i].position.y += world->movements[i].velocity.y * dt;

            if (world->transforms[i].position.x > SCREENWIDTH || world->transforms[i].position.x < 0 ||
            world->transforms[i].position.y > SCREENHEIGHT || world->transforms[i].position.x < 0) {
                world->masks[i] |= COMP_DEAD;
            }
        }
        else {
            world->transforms[i].position.x += world->movements[i].velocity.x * dt;
            world->transforms[i].position.y += world->movements[i].velocity.y * dt;
        }
    
    //Update Hurtbox/Hitbox Position
        if (world->masks[i] & COMP_COLLIDER) {
            world->colliders[i].collisionBox.x = world->transforms[i].position.x;
            world->colliders[i].collisionBox.y =  world->transforms[i].position.y;
        }

    }
}

static void movement_AITrackingTargetDirection(World *world, int ID) {

    //GUARD (no target, sets directions to 0 just in case)
    if (world->aicomps[ID].target == INVALID_ENTITY || world->aicomps[ID].state != AI_AGGRO) {
        world->movements[ID].direction = (Vector2){0.0f, 0.0f};
        return;
    }

    //Get direction based on target position relative to entity's own...
    float dx = world->transforms[world->aicomps[ID].target].position.x - world->transforms[ID].position.x;
    float dy = world->transforms[world->aicomps[ID].target].position.y - world->transforms[ID].position.y;
    
    float length = sqrtf((dx * dx) + (dy * dy));

    //GUARD (do not divide by zero)
    if (length > 0.00001f) {
        world->movements[ID].direction = (Vector2){(dx / length), (dy / length)};
    } else {
        world->movements[ID].direction = (Vector2){0.0f, 0.0f};
    }
}
static void movement_AIPatrol(World *world, int ID, float currentSpeed, float dt) {

    //GUARD
    if (world->aicomps[ID].state != AI_PATROL) {return;}

    //epsilon AKA "close-enough value", using entity's "speed * dt" better prevents overshooting
    float eps = (currentSpeed * dt);

    //Get direction based on current patrol destination
    float dx = world->patrols[ID].currentDestination.x - world->transforms[ID].position.x;
    float dy = world->patrols[ID].currentDestination.y - world->transforms[ID].position.y;
    
    float length = sqrtf((dx * dx) + (dy * dy));

    if (length > eps) { //if NOT close-enough = keep patrolling
        world->movements[ID].direction = (Vector2){(dx / length), (dy / length)};
    } else if (length <= eps) { //if CLOSE ENOUGH switch currentDesination (important to keep: '<=' and NOT just '<' )
        
        //since close enough: snap both dir and pos to avoid glitches
        world->movements[ID].direction = (Vector2){0.0f, 0.0f};
        world->transforms[ID].position = world->patrols[ID].currentDestination;

        float nearEndX = world->patrols[ID].endPosition.x - world->patrols[ID].currentDestination.x;
        float nearEndY = world->patrols[ID].endPosition.y - world->patrols[ID].currentDestination.y;

        //layman: if near endPatrol switch currentDest to startPatrol, else switch currentDest to endPatrol...
        if (fabsf(nearEndX) < 0.01f && fabsf(nearEndY) < 0.01f) {
            world->patrols[ID].currentDestination = world->patrols[ID].startPosition;
        } else {
            world->patrols[ID].currentDestination = world->patrols[ID].endPosition;
        }
    }
}