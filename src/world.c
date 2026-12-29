#include <stdio.h>
#include <string.h>
#include "config.h"
#include "world.h"

const int tile64 = 40;

void world_Init(World *world) {

    //fresh start (complete wipe, hopefully)
    memset(world, 0, sizeof(*world));

    //outer loop rows, inner loop columns results in all elements filled, remember the loop does y-axis first and then the inner loop does the x-axis (for assigning Vector2 values...)
    uint32_t k = 0;
    for (uint32_t row = 0; row < MAX_ROWS; row++){
        for (uint32_t col = 0; col < MAX_COLS; col++){
            if (k >= (MAX_ROWS * MAX_COLS)) {printf("world->worldGrid buffer overflow, y u dumb?"); break;}
            world->worldGrid[k++] =  (Vector2){col, row};
        }
    }
}

void world_InitGroundFloor(World *world){
    int maxLoop = MAX_COLS * MAX_ROWS;

    for (int i = 0; i < maxLoop; i++) {
        world->TheGrid.ground[i] = GetRandomValue(PGT_GRASS_01, PGT_GRASS_03);
    }
}
void world_RenderGroundFloor(const Texture2D *currentTextureAtlas, const World *world) {
    int maxLoop = MAX_COLS * MAX_ROWS;

    for (int i = 0; i < maxLoop; i++) {

        //Skip empty tile
        if (world->TheGrid.ground[i] == PGT_NONE) {continue;}

        DrawTexturePro(
            *currentTextureAtlas,
            (Rectangle){       //tile on atlas used
                world->TheGrid.ground[i] * TILESIZE,
                0,
                TILESIZE,
                -TILESIZE
            },
            (Rectangle){      //on-screen render position
                (i % MAX_COLS) * TILESIZE,
                (i / MAX_COLS) * TILESIZE,
                TILESIZE,
                TILESIZE
            },
            (Vector2){0.0f, 0.0f},
            0.0f,
            WHITE
        );
    }
}
Entity world_CreateEntity(World *world) {

    //Purpose: increments the entityCount to keep track on the amount of entities created and avoid going over MAX_ENTITIES...

    //Scan for empty entityCount slot before assigning one from the "end" of the counter and incrementing...
    for (uint32_t i = 0; i < world->entityHighWaterCount; i++) {
        if (world->masks[i] == COMP_NONE) {
            return i;
        }
    }

    //After the scan for empty slots falls through we check if we've actually reached max limit...
    if (world->entityHighWaterCount >= MAX_ENTITIES) {printf("Entity limit reached.\nShit's cooked, dawg!"); return MAX_ENTITIES;}
    
    //Should be safe to execute this part, if both the safety check AND the scan falls through...
    uint32_t entityID = world->entityHighWaterCount;
    world->entityHighWaterCount += 1;
    return entityID;

    /* Look into generational 16bit x 16bit IDs to solve future "dangling IDs" problems */
}

bool world_DestroyEntity(World *world, Entity id) {
    if (id < MAX_ENTITIES && world->masks[id] != COMP_NONE) {
        world->masks[id] |= COMP_DEAD;
        //world->masks[id] = COMP_NONE;
        return true;
    } else {
        return false;
    }
}

void world_ClearDeadEntities_Update(World *world) {
    for (int i = 0; i < world->entityHighWaterCount; i++) {
        if ((world->masks[i] & COMP_DEAD) != COMP_DEAD) {continue;}
        /* WORKS AS LONG AS:
        1. All other functions/updaters have proper Mask-check GUARDS.

        2. No malloc pointer memory freeing shenanigans i required in ANY of the components

        3. For the most part, if this updater is always the LAST IN LINE
        */
        world->masks[i] = COMP_NONE;
    }
}

void world_CubeWallFloorSpawner(World *world) {

    for (int i = 0; i < (SCREENWIDTH / TILESIZE); i++) {
        
        uint32_t entity = world_CreateEntity(world);

        if (entity >= MAX_ENTITIES) {break;}

        world->transforms[entity] = (transform_Component) {
            .position = {0 + (i * TILESIZE), (SCREENHEIGHT / TILESIZE) * TILESIZE},
            .size = {TILESIZE, TILESIZE},
            .rotation = 0.0f
        };
        world->colliders[entity] = (collider_Component) {
            .collisionBox = (Rectangle){
                    world->transforms[entity].position.x,
                    world->transforms[entity].position.y,
                    world->transforms[entity].size.x,
                    world->transforms[entity].size.y,
                },
            .isImmovable = true,
            .isTrigger = false,
            };
        world->renders[entity] = (render_Component) {
            .color = RED,
            .isVisible = true,
            .type = RND_REC,
            .texture = NULL,
            .zIndex = 0,
            };
        world->masks[entity] = 
            COMP_TRANSFORM | COMP_COLLIDER | COMP_RENDER;

        uint32_t entityTop = world_CreateEntity(world);

        if (entityTop >= MAX_ENTITIES) {break;}

        world->transforms[entityTop] = (transform_Component) {
            .position = {0 + (i * TILESIZE), TILESIZE},
            .size = {TILESIZE, TILESIZE},
            .rotation = 0.0f
        };
        world->colliders[entityTop] = (collider_Component) {
            .collisionBox = (Rectangle){
                    world->transforms[entityTop].position.x,
                    world->transforms[entityTop].position.y,
                    world->transforms[entityTop].size.x,
                    world->transforms[entityTop].size.y,
                },
            .isImmovable = true,
            .isTrigger = false,
            };
        world->renders[entityTop] = (render_Component) {
            .color = RED,
            .isVisible = true,
            .type = RND_REC,
            .texture = NULL,
            .zIndex = 0,
            };
        world->masks[entityTop] = 
            COMP_TRANSFORM | COMP_COLLIDER | COMP_RENDER;
    }
}

void world_Debug(const World *world, bool show) {

    if (show){
    //TWO SEPARATE LOOPS (PROBABLY ABOUT AS EFFICIENT IT GETS BRUV)
        for (int row = 0; row < MAX_ROWS; row++) {
            DrawLine(0, (row + 1) * TILESIZE, SCREENWIDTH, (row + 1) * TILESIZE, BLACK);
        }
        for (int col = 0; col < MAX_COLS; col++) {
            DrawLine(col * TILESIZE, 0, col * TILESIZE, SCREENHEIGHT, BLACK);
        }
    //World usage lögic
        int maxWorldLoop = (sizeof(world->worldGrid) /  sizeof(world->worldGrid[0]));
        int textSize = 10;
        for (int i = 0; i < maxWorldLoop; i++) {
            Vector2 cell = world->worldGrid[i];

            const char *text = TextFormat("(%0.f, %0.f)", cell.x, cell.y);
            
            DrawText(text, cell.x * TILESIZE, ((cell.y + 1) * TILESIZE) - textSize, textSize, RED);

            //test, it works
            //DrawRectangleLines(cell.x * TILESIZE, ((cell.y + 1) * TILESIZE) - TILESIZE, TILESIZE, TILESIZE, BLACK);
        }
    }
/*     
    //NESTED FOR CUBES (INEFFICIENT AF BRUV)
        for (int row = 0; row < MAX_ROWS; row++) {
            for (int col = 0; col < MAX_COLS; col++) {
                DrawRectangleLines(col * TILESIZE, (row + 1) * TILESIZE, TILESIZE, -TILESIZE, BLACK);
            }
        }
 */
}

void world_displayScore(const World *world) {
    int textSize = 20;
    const char *text = TextFormat("Score: %d", world->scoreTracker);
    DrawText(text, 11, (TILESIZE * 3) - 1, textSize, ORANGE);
    DrawText(text, 10, TILESIZE * 3, textSize, YELLOW);
}