#include <stdio.h>
#include "dev_Tools.h"

Circle dt_TransformToCircle(World *world, int id){

    if ((world->masks[id] & COMP_TRANSFORM) != COMP_TRANSFORM) {printf("dt_TransformToCircle id:%d failed", id); return (Circle){(Vector2){0, 0}, 0};}

    return (Circle){
        .center.x = world->transforms[id].position.x + (world->transforms[id].size.x * 0.5f),
        .center.y = world->transforms[id].position.y - (world->transforms[id].size.y * 0.5f),
        .radiusSize = (world->transforms[id].size.x * 0.5f),
    };
}

void dt_DrawCircle(Circle c, Color color) {
    DrawCircleV(c.center, c.radiusSize, color);
    DrawCircleLinesV(c.center, c.radiusSize, RAYWHITE);
}

void draw_TextureProLB(const Texture2D *currentTextureAtlas, const World *world, Entity id) {
    /*
        This is just how I have to do the math to get projectiles to render properly without affecting other non-rotational entities like the player
        Basically OFFSET the "on-screen render position" triangle and then DE-OFFSET it with the Origin Vector (Raylib stupidities just because I want Bottom-Left Anchoring)
    */
            DrawTexturePro(
                *currentTextureAtlas,
                (Rectangle){       //tile on atlas used
                    world->renders[id].pgt_Enum * TILESIZE,
                    0,
                    TILESIZE,
                    -TILESIZE
                },
                (Rectangle){      //on-screen render position
                world->transforms[id].position.x + (world->transforms[id].size.x * 0.5f), //have to do these changes here (raylib quirk if I want LB anchor)
                world->transforms[id].position.y - (world->transforms[id].size.y * 0.5f),
                world->transforms[id].size.x,
                world->transforms[id].size.y},
                (Vector2){      //origin de-offsets again for projectiles' sake
                    world->transforms[id].size.x * 0.5f,
                    world->transforms[id].size.y * 0.5f
                },
                world->transforms[id].rotation,
                WHITE
            );
}

Vector2 dt_GetCenterV2(const World *world, int id) {

    //GUARD
    if ((world->masks[id] & COMP_TRANSFORM) != COMP_TRANSFORM) {return (Vector2){0.0f, 0.0f};}

    return (Vector2){world->transforms[id].position.x + (world->transforms[id].size.x * 0.5f), world->transforms[id].position.y - (world->transforms[id].size.y * 0.5f)};
}