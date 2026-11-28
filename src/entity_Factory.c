#include "entity_Factory.h"

void entity_createWall(World *world, Vector2 position) {
    Entity wall = world_CreateEntity(world);
        world->transforms[wall] = (transform_Component) {
            .position = position,
            .size = {TILESIZE, TILESIZE},
            .rotation = 0.0f
        };
        world->colliders[wall] = (collider_Component) {
            .collisionBox = (Rectangle){
                    world->transforms[wall].position.x,
                    world->transforms[wall].position.y,
                    world->transforms[wall].size.x,
                    world->transforms[wall].size.y,
                },
            .isImmovable = true,
            .isTrigger = false,
            };
        world->renders[wall] = (render_Component) {
            .color = RED,
            .isVisible = true,
            .type = RND_REC,
            .texture = NULL,
            .zIndex = 0,
            };
        world->masks[wall] = 
            COMP_TRANSFORM | COMP_COLLIDER | COMP_RENDER;
}

void entity_createEnemy(World *world, Vector2 position) {

}

void entity_createDaBomb(World *world, Vector2 position) {
    Entity bomb = world_CreateEntity(world);
        world->transforms[bomb] = (transform_Component) {
            .position = position,
            .size = {TILESIZE, TILESIZE},
            .rotation = 0.0f
        };
        world->movements[bomb] = (movement_Component) {
            .direction = {0, 0},
            .velocity = {0, 0},
            .speed = 6.0f,
            .speedMultiplier = 1.0f,
            .canMove = true,
            .isProjectile = true,
        };

    //Logic almost work, except the angles become static...
        world->movements[bomb].direction.x = (position.x < (SCREENWIDTH * 0.5f)) ? 1.0f : -1.0f;
        world->movements[bomb].direction.y = (position.y < (SCREENHEIGHT * 0.5f)) ? 1.0f : -1.0f;

        world->colliders[bomb] = (collider_Component) {
            .collisionBox = (Rectangle){
                    world->transforms[bomb].position.x,
                    world->transforms[bomb].position.y,
                    world->transforms[bomb].size.x,
                    world->transforms[bomb].size.y,
                },
            .isImmovable = false,
            .isTrigger = true,
            };
        world->renders[bomb] = (render_Component) {
            .color = BLACK,
            .isVisible = true,
            .type = RND_REC,
            .texture = NULL,
            .zIndex = 0,
            };
        world->masks[bomb] = 
            COMP_TRANSFORM | COMP_COLLIDER | COMP_RENDER | COMP_MOVEMENT;
}
void entity_createBIGCHEESE(World *world, Vector2 position) {
    Entity cheese = world_CreateEntity(world);
        world->transforms[cheese] = (transform_Component) {
            .position = position,
            .size = {TILESIZE, TILESIZE},
            .rotation = 0.0f
        };
        world->colliders[cheese] = (collider_Component) {
            .collisionBox = (Rectangle){
                    world->transforms[cheese].position.x,
                    world->transforms[cheese].position.y,
                    world->transforms[cheese].size.x,
                    world->transforms[cheese].size.y,
                },
            .isImmovable = false,
            .isTrigger = true,
            };
        world->renders[cheese] = (render_Component) {
            .color = YELLOW,
            .isVisible = true,
            .type = RND_REC,
            .texture = NULL,
            .zIndex = 0,
            };
        world->masks[cheese] = 
            COMP_TRANSFORM | COMP_COLLIDER | COMP_RENDER;
}