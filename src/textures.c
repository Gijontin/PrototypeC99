#include "textures.h"

Texture2D t2d_cheese;
Texture2D t2d_speedBuff;
Texture2D t2d_daBomb;

RenderTexture2D PG_canvas;

void textures_proceduralGeneration(const ProgramPalette *pal){
    Vector2 pos = {0.0f, (float)TILESIZE};
    Vector2 size = {(float)TILESIZE, (float)TILESIZE};
    PG_canvas = LoadRenderTexture(TILESIZE, TILESIZE); //reserves memory for a canvas in the GPUs VRAM, use it to produce a rendertexture2d struct

    BeginTextureMode(PG_canvas); //input whatever canvas I wanna use
    //anything I draw here gets rendered to the canvas during run-time
    ClearBackground(BLANK);
            DrawRectanglePro((Rectangle){
                0,
                TILESIZE,
                TILESIZE,
                TILESIZE},
                (Vector2){0.0f, TILESIZE},
                0.0f,
                pal->shadow);
            //TOP TRIANGLE (HIGHLIGHT) //Raylib's Order: Top (pointy tip) / Bottom-Left / Bottom-right
            DrawTriangle( //raylib draws triangle counter-clockwise that's why it's fucked like this for the top (downward pointing) triangle...
                (Vector2){pos.x, pos.y - size.y},                              //top-left
                (Vector2){pos.x + (size.x * 0.5f), pos.y - (size.y * 0.5f)}, //bottom-center
                (Vector2){pos.x + size.x, pos.y - size.y},         //top-right
                pal->midlight
            );
            //RIGHT SIDE TRIANGLE //Raylib's Order: Top (pointy tip) / Bottom-Left / Bottom-right
            DrawTriangle(
                (Vector2){pos.x + (size.x * 0.5f), pos.y - (size.y * 0.5f)},//center
                (Vector2){pos.x + size.x, pos.y},//bottom-right
                (Vector2){pos.x + size.x, pos.y - size.y},//top-right
                pal->control_bg
            );
            //BOTTOM TRIANGLE (SHADOW) //Raylib's Order: Top (pointy tip) / Bottom-Left / Bottom-right
            DrawTriangle(
                (Vector2){pos.x + (size.x * 0.5f), pos.y - (size.y * 0.5f)},
                pos,
                (Vector2){pos.x + size.x, pos.y},
                pal->darkshadow
            );
    EndTextureMode();
}

void textures_RebakeRenderPalette(const ProgramPalette *pal){
    Vector2 pos = {0.0f, (float)TILESIZE};
    Vector2 size = {(float)TILESIZE, (float)TILESIZE};

    BeginTextureMode(PG_canvas); //input whatever canvas I wanna use
    //anything I draw here gets rendered to the canvas during run-time
    ClearBackground(BLANK);
            DrawRectanglePro((Rectangle){
                0,
                TILESIZE,
                TILESIZE,
                TILESIZE},
                (Vector2){0.0f, TILESIZE},
                0.0f,
                pal->shadow);
            //TOP TRIANGLE (HIGHLIGHT) //Raylib's Order: Top (pointy tip) / Bottom-Left / Bottom-right
            DrawTriangle( //raylib draws triangle counter-clockwise that's why it's fucked like this for the top (downward pointing) triangle...
                (Vector2){pos.x, pos.y - size.y},                              //top-left
                (Vector2){pos.x + (size.x * 0.5f), pos.y - (size.y * 0.5f)}, //bottom-center
                (Vector2){pos.x + size.x, pos.y - size.y},         //top-right
                pal->midlight
            );
            //RIGHT SIDE TRIANGLE //Raylib's Order: Top (pointy tip) / Bottom-Left / Bottom-right
            DrawTriangle(
                (Vector2){pos.x + (size.x * 0.5f), pos.y - (size.y * 0.5f)},//center
                (Vector2){pos.x + size.x, pos.y},//bottom-right
                (Vector2){pos.x + size.x, pos.y - size.y},//top-right
                pal->control_bg
            );
            //BOTTOM TRIANGLE (SHADOW) //Raylib's Order: Top (pointy tip) / Bottom-Left / Bottom-right
            DrawTriangle(
                (Vector2){pos.x + (size.x * 0.5f), pos.y - (size.y * 0.5f)},
                pos,
                (Vector2){pos.x + size.x, pos.y},
                pal->darkshadow
            );
    EndTextureMode();
}

void textures_Init() {
    t2d_cheese    = LoadTexture("C:/Users/Admin/Projects/Prototype_C99/assets/cheese.png");
    t2d_speedBuff = LoadTexture("C:/Users/Admin/Projects/Prototype_C99/assets/speed_potion.png");
    t2d_daBomb    = LoadTexture("C:/Users/Admin/Projects/Prototype_C99/assets/daBomb.png");
}

void textures_DInit() {
    UnloadTexture(t2d_cheese);
    UnloadTexture(t2d_speedBuff);

    UnloadRenderTexture(PG_canvas);
}