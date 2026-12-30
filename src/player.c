#include <stdio.h>
#include "config.h"
#include "player.h"

Entity player = 0;

void player_Init(World *world, Entity *player, Vector2 spawnPos){
    *player = world_CreateEntity(world); //sets player (ID) to 0 and bump up the world.entityCount to 1 (which will assign ID '1' to next Entity)
    //TRANSFORM
        world->transforms[*player] = (transform_Component) {
            .position = spawnPos,
            .size = {TILESIZE, TILESIZE},
            .rotation = 0.0f,
            };
    //MOVEMENT
        world->movements[*player] = (movement_Component) {
            .speed = 4.0f,
            .speedMultiplier = 1.5f, //conditionally applied...
            .canMove = true,

            //platformer variables
            .gravity = 0.0f, //0.60f felt pretty fine for a platformer
            .jumpForce = 15.0f,
            .maxFallSpeed = 20.0f, //make sure to keep it below half of a tilesize...
            .isGrounded = false,
            };
    //COLLISION (DEPENDS ON TRANSFORM)
        world->colliders[*player] = (collider_Component) {
            .collisionBox = (Rectangle){
                    world->transforms[*player].position.x,
                    world->transforms[*player].position.y,
                    world->transforms[*player].size.x,
                    world->transforms[*player].size.y,
                },
            .isImmovable = false,
            .isTrigger = false,
            };
    //HEALTH
        world->healths[*player] = (health_Component) {
            .maxHealth = 3,
            .health = 3,
        };
    //TEXTURES
        world->renders[*player] = (render_Component) {
            .color = BLUE,
            .isVisible = true,
            .type = RND_PGT,
            .pgt_Enum = PGT_RACCOON,
            // .pgt_Enum = PGT_MALECHAR,
            .texture = NULL,
            .zIndex = 0,
            };
    //BITMASK
            world->masks[*player] = 
            COMP_TRANSFORM | COMP_MOVEMENT | COMP_COLLIDER | COMP_RENDER | COMP_PLAYER_INPUT | COMP_HEALTH;
}

void player_DebugShowHealth(World *world, const Entity *playerID) {
    const char *text = TextFormat("Player Health:%d", world->healths[*playerID].health);
    DrawText(text, 10, 20 * 8, 20, BLACK);
}