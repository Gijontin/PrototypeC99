#include <stdio.h>
#include "render_System.h"
#include "dev_Tools.h"

void renderSystem_Draw(const World *world) {
    
    uint32_t required = COMP_TRANSFORM | COMP_RENDER;

    for (uint32_t i = 0; i < world->entityHighWaterCount; i++) {

    //DEAD - render "tombstone"
        if ((world->masks[i] & COMP_DEAD) == COMP_DEAD) {
            DrawRectanglePro((Rectangle){
                world->transforms[i].position.x,
                world->transforms[i].position.y,
                world->transforms[i].size.x,
                world->transforms[i].size.y},
                (Vector2){0.0f, world->transforms[i].size.y},
                world->transforms[i].rotation,
                GRAY);
        }

        if ((world->masks[i] & required) != required) {continue;}
        if (!world->renders[i].isVisible) {continue;}
    //RENDER-SWITCH
        switch (world->renders[i].type)
        {
        case RND_CIRCLE: {
            dt_DrawCircle(dt_TransformToCircle(world, i), world->renders[i].color);
        }
        break;
        case RND_REC: {
            DrawRectanglePro((Rectangle){
                world->transforms[i].position.x,
                world->transforms[i].position.y,
                world->transforms[i].size.x,
                world->transforms[i].size.y},
                (Vector2){0.0f, world->transforms[i].size.y},
                world->transforms[i].rotation,
                world->renders[i].color);
        }
        break;
        case RND_SPRITE: {
            //GUARD
            if (world->renders[i].texture == NULL) {break;}

            //optimzing this in the future comes down to sorting entities by which texture they're using, so everyone that uses the cheese is done in a batch, everyone who uses something else is down in their batc etc etc...

            //make it less anoying to type the DrawTexturePro...
            transform_Component *tf = &world->transforms[i];
            Texture2D *txt2d = world->renders[i].texture;

            DrawTexturePro(
                *txt2d,
                (Rectangle){0.0f, 0.0f, (float)txt2d->width, (float)txt2d->height}, //just which frame to take form the image (mostly for animations)
                (Rectangle){tf->position.x, tf->position.y - tf->size.y, tf->size.x, tf->size.y}, //destination on screen, and size compression to whatever transform is set to...
                (Vector2){0.0f, 0.0f}, //anchor point when rotating, so I would want to change this into the center of the image if I wanted a spinning animation, like a sawblade...
                0.0f, //amount of rotation
                WHITE
            );
        }
        break;
        
        default:
            break;
        }
    }

}
/* void renderSystem_Draw(const transform_Component *tc, const render_Component *rc) {
    
    if (!rc->isVisible) {return;}

    switch (rc->type)
    {
    case RND_CIRCLE: {

    }
    break;
    case RND_REC: {
        DrawRectanglePro((Rectangle){tc->position.x, tc->position.y, tc->size.x, tc->size.y}, (Vector2){0.0f, tc->size.y} ,tc->rotation, rc->color);
    }
    break;
    case RND_SPRITE: {

    }
    break;
    
    default:
        break;
    }
} */