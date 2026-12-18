#include <stdio.h>
#include "render_System.h"
#include "dev_Tools.h"
#include "textures.h" //temporary include to test run-time generated textures

void renderSystem_Draw(const World *world, const ProgramPalette *pal) {
    
    //GUARD
    if (pal == NULL) {return;}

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
            continue; //big
        }

        if ((world->masks[i] & required) != required) {continue;}
        if (!world->renders[i].isVisible) {continue;}
    //RENDER-SWITCH
        switch (world->renders[i].type)
        {
        case RND_CIRCLE: {
            //dt_DrawCircle(dt_TransformToCircle(world, i), pal->highlight);
            dt_DrawCircle(dt_TransformToCircle(world, i), world->renders[i].color);
        }
        break;
        case RND_REC: {
            //----------------------------- RenderTexture2D compiled the rec/triangle calls into a texture2d on run-time and the texture just exists for the duration of the program
            /* by doing this I'm paying the vertex-math once at run time instead of per-entity rendered, probably big computational win for the CPU (alas marginal on modern hardware)*/
            DrawTexturePro(
                PG_canvas.texture,
                (Rectangle){
                    0,
                    0,
                    TILESIZE,
                    -TILESIZE
                },
                (Rectangle){
                world->transforms[i].position.x,
                world->transforms[i].position.y,
                world->transforms[i].size.x,
                world->transforms[i].size.y},
                (Vector2){0.0f, TILESIZE},
                0.0f,
                WHITE
            );
            //---------------------------------
            // DrawRectanglePro((Rectangle){
            //     world->transforms[i].position.x,
            //     world->transforms[i].position.y,
            //     world->transforms[i].size.x,
            //     world->transforms[i].size.y},
            //     (Vector2){0.0f, world->transforms[i].size.y},
            //     world->transforms[i].rotation,
            //     pal->shadow);
            // //TOP TRIANGLE (HIGHLIGHT) //Raylib's Order: Top (pointy tip) / Bottom-Left / Bottom-right
            // DrawTriangle( //raylib draws triangle counter-clockwise that's why it's fucked like this for the top (downward pointing) triangle...
            //     (Vector2){world->transforms[i].position.x, world->transforms[i].position.y - world->transforms[i].size.y},                              //top-left
            //     (Vector2){world->transforms[i].position.x + (world->transforms[i].size.x * 0.5f),world->transforms[i].position.y - (world->transforms[i].size.y * 0.5f)}, //bottom-center
            //     (Vector2){world->transforms[i].position.x + world->transforms[i].size.x, world->transforms[i].position.y - world->transforms[i].size.y},         //top-right
            //     pal->midlight
            // );
            // //RIGHT SIDE TRIANGLE //Raylib's Order: Top (pointy tip) / Bottom-Left / Bottom-right
            // DrawTriangle(
            //     (Vector2){world->transforms[i].position.x + (world->transforms[i].size.x * 0.5f), world->transforms[i].position.y - (world->transforms[i].size.y * 0.5f)},//center
            //     (Vector2){world->transforms[i].position.x + world->transforms[i].size.x, world->transforms[i].position.y},//bottom-right
            //     (Vector2){world->transforms[i].position.x + world->transforms[i].size.x, world->transforms[i].position.y - world->transforms[i].size.y},//top-right
            //     pal->control_bg
            // );
            // //BOTTOM TRIANGLE (SHADOW) //Raylib's Order: Top (pointy tip) / Bottom-Left / Bottom-right
            // DrawTriangle(
            //     (Vector2){world->transforms[i].position.x + (world->transforms[i].size.x * 0.5f), world->transforms[i].position.y - (world->transforms[i].size.y * 0.5f)},
            //     world->transforms[i].position,
            //     (Vector2){world->transforms[i].position.x + world->transforms[i].size.x, world->transforms[i].position.y},
            //     pal->darkshadow
            // );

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
                pal->highlight//WHITE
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