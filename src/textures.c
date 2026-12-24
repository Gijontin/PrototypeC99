#include "textures.h"
#include "UI.h"

Texture2D t2d_cheese;
Texture2D t2d_speedBuff;
Texture2D t2d_daBomb;

RenderTexture2D PG_canvas;

//prototype declarations:
void textures_DrawSword(int col, const ProgramPalette *pal);
void textures_DrawWall(int col, const ProgramPalette *pal);
void textures_DrawBomb(int col, const ProgramPalette *pal);
void textures_DrawCheese(int col, const ProgramPalette *pal);
void textures_DrawPotion(int col, const ProgramPalette *pal);
void textures_DrawKeith(int col, const ProgramPalette *pal);
void textures_DrawSpeedBoots(int col, const ProgramPalette *pal);

//static const should make it read-only
static const procedurallyGeneratedTexture TileTextureFn[] = {
    textures_DrawWall,
    textures_DrawSword,
    textures_DrawBomb,
    textures_DrawCheese,
    textures_DrawPotion,
    textures_DrawKeith,
    textures_DrawSpeedBoots,
};

void textures_proceduralGeneration(const ProgramPalette *pal){
    Vector2 pos = {0.0f, (float)TILESIZE};
    Vector2 size = {(float)TILESIZE, (float)TILESIZE};
    int safeCol = (sizeof(TileTextureFn) / sizeof(TileTextureFn[0]));
    PG_canvas = LoadRenderTexture(TILESIZE * safeCol, TILESIZE); //note: width determined by the element-size of fnptr array "TileTextureFn"

    /*
    Assmuming 64px tilesize:
    2D arrays best suited for any PC from 2010 or older | a long 1D array is riskier when it comes to textures on the GPU's VRAM...

    - I can do a 16x16 tile grid and most PCs as old as from 2002 should handle it

    - 32x32 and PCs a bit younger 2005-2010 should be able to do it (DirectX 9.0 and/or OpenGL 2.0)

    */

    BeginTextureMode(PG_canvas); //input whatever canvas I wanna use
    //anything I draw here gets rendered to the canvas during run-time
    ClearBackground(BLANK);
    for (int i = 0; i < safeCol; i++) {
        TileTextureFn[i](i * TILESIZE, pal);
    }
    EndTextureMode();
}

void textures_RebakeRenderPalette(const ProgramPalette *pal){
    Vector2 pos = {0.0f, (float)TILESIZE};
    Vector2 size = {(float)TILESIZE, (float)TILESIZE};
    int safeCol = (sizeof(TileTextureFn) / sizeof(TileTextureFn[0]));

    BeginTextureMode(PG_canvas); //input whatever canvas I wanna use
    //anything I draw here gets rendered to the canvas during run-time
    ClearBackground(BLANK);
    for (int i = 0; i < safeCol; i++) {
        TileTextureFn[i](i * TILESIZE, pal);
    }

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

void textures_DrawSword(int col, const ProgramPalette *pal) {
// GOOGLE LLM: x, y = top-left corner of the 64x64 icon bounding box; c = silhouette color
    float x = col, y = 0.0f;
    Color c = BLACK;
    float s = (float)TILESIZE / 64.0f;

    // Blade shaft (centered at 36, 28, rotated -45 deg toward top-right)
    DrawRectanglePro((Rectangle){ x + 36.0f * s, y + 28.0f * s, 40.0f * s, 8.0f * s }, (Vector2){ 20.0f * s, 4.0f * s }, -45.0f, GRAY);

    // Blade tip (counter-clockwise winding for raylib)
    DrawTriangle((Vector2){ x + 58.0f * s, y + 6.0f * s }, (Vector2){ x + 47.0f * s, y + 11.0f * s }, (Vector2){ x + 53.0f * s, y + 17.0f * s }, GRAY);

    // Crossguard (perpendicular to blade at 20, 44)
    DrawRectanglePro((Rectangle){ x + 20.0f * s, y + 44.0f * s, 6.0f * s, 24.0f * s }, (Vector2){ 3.0f * s, 12.0f * s }, -45.0f, GOLD);

    // Grip & pommel
    DrawRectanglePro((Rectangle){ x + 13.0f * s, y + 51.0f * s, 12.0f * s, 5.0f * s }, (Vector2){ 6.0f * s, 2.5f * s }, -45.0f, BROWN);
    DrawCircleV((Vector2){ x + 8.0f * s, y + 56.0f * s }, 4.5f * s, GOLD);
}
void textures_DrawWall(int col, const ProgramPalette *pal) {
    Vector2 pos = {col, (float)TILESIZE};
    Vector2 size = {(float)TILESIZE, (float)TILESIZE};
    //LEFT TRIANGLE
    DrawTriangle(
        (Vector2){pos.x, pos.y - size.y},                            //top-left
        pos,                                                         //bottom-left
        (Vector2){pos.x + (size.x * 0.5f), pos.y - (size.y * 0.5f)}, //center
        pal->shadow
    );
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
}
void textures_DrawBomb(int col, const ProgramPalette *pal) {
    float x = col, y = 0.0f;
    float s = (float)TILESIZE / 64.0f;

    // Bomb body (dark iron circle shifted slightly bottom-left to make room for fuse)
    DrawCircleV((Vector2){ x + 28.0f * s, y + 38.0f * s }, 20.0f * s, (Color){ 35, 38, 46, 255 });

    // Subtle glossy highlight shine on top-left of the sphere
    DrawCircleSector((Vector2){ x + 22.0f * s, y + 32.0f * s }, 11.0f * s, 195.0f, 255.0f, 12, (Color){ 90, 98, 115, 255 });
    DrawCircleV((Vector2){ x + 20.0f * s, y + 29.0f * s }, 3.0f * s, (Color){ 170, 180, 200, 255 });

    // Fuse collar / cap on top-right of the bomb
    DrawRectanglePro((Rectangle){ x + 41.0f * s, y + 24.0f * s, 10.0f * s, 6.0f * s }, (Vector2){ 5.0f * s, 3.0f * s }, 45.0f, (Color){ 75, 80, 92, 255 });

    // Fuse cord (two angled segments)
    DrawLineEx((Vector2){ x + 43.0f * s, y + 22.0f * s }, (Vector2){ x + 50.0f * s, y + 14.0f * s }, 3.0f * s, (Color){ 185, 145, 95, 255 });
    DrawLineEx((Vector2){ x + 50.0f * s, y + 14.0f * s }, (Vector2){ x + 55.0f * s, y + 15.0f * s }, 3.0f * s, (Color){ 185, 145, 95, 255 });

    // Fuse spark (orange outer glow + bright yellow core)
    DrawPoly((Vector2){ x + 56.0f * s, y + 15.0f * s }, 4, 6.0f * s, 0.0f, ORANGE);
    DrawCircleV((Vector2){ x + 56.0f * s, y + 15.0f * s }, 2.5f * s, YELLOW);
}
void textures_DrawCheese(int col, const ProgramPalette *pal) {
    float x = col, y = 0.0f;
    float s = (float)TILESIZE / 64.0f;

    Color cTop  = (Color){ 255, 224, 65, 255 };   // Bright yellow top face
    Color cSide = (Color){ 225, 175, 25, 255 };   // Shaded cut side facing front-left
    Color cHole = (Color){ 175, 120, 15, 255 };   // Swiss cheese holes
    Color cRim  = (Color){ 255, 242, 145, 255 };  // Top-edge highlight

    // Top triangular face (tip pointing front-right at (54, 32), back rind hidden on far right)
    DrawTriangle(
        (Vector2){ x + 54.0f * s, y + 32.0f * s },  // Front-right pointed tip
        (Vector2){ x + 28.0f * s, y + 14.0f * s },  // Far-right back corner (rind edge connects here to tip)
        (Vector2){ x + 10.0f * s, y + 26.0f * s },  // Back-left corner
        cTop
    );

    // Front-left vertical cut face (quad made of 2 counter-clockwise triangles)
    DrawTriangle(
        (Vector2){ x + 10.0f * s, y + 26.0f * s },
        (Vector2){ x + 10.0f * s, y + 44.0f * s },
        (Vector2){ x + 54.0f * s, y + 50.0f * s },
        cSide
    );
    DrawTriangle(
        (Vector2){ x + 10.0f * s, y + 26.0f * s },
        (Vector2){ x + 54.0f * s, y + 50.0f * s },
        (Vector2){ x + 54.0f * s, y + 32.0f * s },
        cSide
    );

    // Subtle highlight along the front-facing top cut edge
    DrawLineEx((Vector2){ x + 10.0f * s, y + 26.0f * s }, (Vector2){ x + 54.0f * s, y + 32.0f * s }, 1.5f * s, cRim);

    // Swiss cheese holes on the top and cut side face
    DrawEllipse((int)(x + 28.0f * s), (int)(y + 22.0f * s), 4.5f * s, 2.0f * s, cSide);
    DrawEllipse((int)(x + 36.0f * s), (int)(y + 39.0f * s), 4.0f * s, 4.5f * s, cHole);
    DrawEllipse((int)(x + 20.0f * s), (int)(y + 36.0f * s), 3.0f * s, 3.5f * s, cHole);
    DrawCircleV((Vector2){ x + 46.0f * s, y + 42.0f * s }, 2.0f * s, cHole);
}
void textures_DrawPotion(int col, const ProgramPalette *pal) {
    float x = col, y = 0.0f;
    float s = (float)TILESIZE / 64.0f;

    Color cGlass   = (Color){ 175, 215, 235, 190 };  // Translucent pale-blue glass
    Color cRim     = (Color){ 215, 240, 255, 230 };  // Glass lip & specular highlight
    Color cLiquid  = (Color){ 220, 45, 75, 255 };    // Ruby health potion liquid
    Color cLiqTop  = (Color){ 255, 95, 120, 255 };   // Lighter meniscus surface
    Color cBubble  = (Color){ 255, 185, 200, 220 };  // Tiny potion bubbles
    Color cCork    = (Color){ 175, 125, 75, 255 };   // Cork stopper
    Color cCorkShd = (Color){ 140, 95, 50, 255 };    // Cork shading

    // Cork stopper (tapered trapezoid: slightly wider at top than bottom)
    DrawTriangle((Vector2){ x + 26.0f * s, y + 6.0f * s }, (Vector2){ x + 28.0f * s, y + 14.0f * s }, (Vector2){ x + 38.0f * s, y + 6.0f * s }, cCork);
    DrawTriangle((Vector2){ x + 38.0f * s, y + 6.0f * s }, (Vector2){ x + 28.0f * s, y + 14.0f * s }, (Vector2){ x + 36.0f * s, y + 14.0f * s }, cCorkShd);

    // Glass neck tube & bottle lip rim
    DrawRectangleRec((Rectangle){ x + 27.0f * s, y + 14.0f * s, 10.0f * s, 11.0f * s }, cGlass);
    DrawRectangleRounded((Rectangle){ x + 24.0f * s, y + 13.0f * s, 16.0f * s, 3.5f * s }, 0.5f, 4, cRim);

    // Round flask glass outer body
    DrawCircleV((Vector2){ x + 32.0f * s, y + 40.0f * s }, 18.0f * s, cGlass);

    // Liquid inside (bottom semicircle + flat meniscus band)
    DrawCircleSector((Vector2){ x + 32.0f * s, y + 40.0f * s }, 15.0f * s, 0.0f, 180.0f, 24, cLiquid);
    DrawRectangleRec((Rectangle){ x + 17.5f * s, y + 38.0f * s, 29.0f * s, 3.0f * s }, cLiqTop);

    // Tiny bubbles inside the liquid
    DrawCircleV((Vector2){ x + 27.0f * s, y + 46.0f * s }, 2.0f * s, cBubble);
    DrawCircleV((Vector2){ x + 36.0f * s, y + 49.0f * s }, 1.5f * s, cBubble);
    DrawCircleV((Vector2){ x + 33.0f * s, y + 43.0f * s }, 1.2f * s, cBubble);

    // Curved glass reflection highlight on the upper-left curve of the bulb
    DrawCircleSector((Vector2){ x + 27.0f * s, y + 35.0f * s }, 10.0f * s, 195.0f, 250.0f, 12, cRim);
    DrawCircleV((Vector2){ x + 25.0f * s, y + 32.0f * s }, 2.2f * s, WHITE);
}
void textures_DrawKeith(int col, const ProgramPalette *pal) {
    float x = col, y = 0.0f;
    float s = (float)TILESIZE / 64.0f;

    Color cFur     = (Color){ 135, 125, 115, 255 };  // Scruffy gray-brown fur
    Color cFurDark = (Color){ 95, 88, 80, 255 };     // Shaded fur / scruff patches
    Color cPink    = (Color){ 235, 155, 165, 255 };  // Tail, ears, nose, and front paw
    Color cBandage = (Color){ 235, 230, 215, 255 };  // Bandage on the missing hind leg

    // Long segmented rat tail curving up on the left
    DrawLineEx((Vector2){ x + 16.0f * s, y + 46.0f * s }, (Vector2){ x + 7.0f * s, y + 41.0f * s }, 3.0f * s, cPink);
    DrawLineEx((Vector2){ x + 7.0f * s, y + 41.0f * s }, (Vector2){ x + 5.0f * s, y + 31.0f * s }, 2.2f * s, cPink);
    DrawLineEx((Vector2){ x + 5.0f * s, y + 31.0f * s }, (Vector2){ x + 10.0f * s, y + 23.0f * s }, 1.5f * s, cPink);

    // Back ear (behind head)
    DrawCircleV((Vector2){ x + 36.0f * s, y + 22.0f * s }, 5.5f * s, cFurDark);
    DrawCircleV((Vector2){ x + 36.5f * s, y + 22.5f * s }, 3.2f * s, cPink);

    // Chonky, pear-shaped obese rat body
    DrawEllipse((int)(x + 28.0f * s), (int)(y + 40.0f * s), 15.0f * s, 13.0f * s, cFur);
    DrawCircleV((Vector2){ x + 23.0f * s, y + 43.0f * s }, 11.0f * s, cFur);

    // Scruffy/patchy fur spots
    DrawCircleV((Vector2){ x + 21.0f * s, y + 35.0f * s }, 3.5f * s, cFurDark);
    DrawCircleV((Vector2){ x + 31.0f * s, y + 45.0f * s }, 3.0f * s, cFurDark);

    // Pointy snout & head facing right
    DrawTriangle(
        (Vector2){ x + 57.0f * s, y + 35.0f * s },  // Nose tip
        (Vector2){ x + 37.0f * s, y + 24.0f * s },  // Top of head
        (Vector2){ x + 37.0f * s, y + 42.0f * s },  // Chin/jaw
        cFur
    );

    // Front ear (in foreground)
    DrawCircleV((Vector2){ x + 32.0f * s, y + 24.0f * s }, 6.0f * s, cFur);
    DrawCircleV((Vector2){ x + 32.5f * s, y + 24.5f * s }, 3.5f * s, cPink);

    // Pink nose, beady red-pink eye, and whiskers
    DrawCircleV((Vector2){ x + 57.5f * s, y + 35.0f * s }, 2.2f * s, cPink);
    DrawCircleV((Vector2){ x + 44.0f * s, y + 31.0f * s }, 2.0f * s, (Color){ 210, 45, 65, 255 });
    DrawLineEx((Vector2){ x + 53.0f * s, y + 37.0f * s }, (Vector2){ x + 61.0f * s, y + 34.0f * s }, 1.0f * s, LIGHTGRAY);
    DrawLineEx((Vector2){ x + 53.0f * s, y + 38.0f * s }, (Vector2){ x + 60.0f * s, y + 40.0f * s }, 1.0f * s, LIGHTGRAY);

    // Front paw resting forward
    DrawEllipse((int)(x + 41.0f * s), (int)(y + 51.0f * s), 4.5f * s, 2.5f * s, cPink);

    // Missing hind leg: short bandaged stump where the back foot should be
    DrawRectanglePro((Rectangle){ x + 19.0f * s, y + 50.0f * s, 6.0f * s, 5.0f * s }, (Vector2){ 3.0f * s, 2.5f * s }, 20.0f, cBandage);
    DrawLineEx((Vector2){ x + 16.5f * s, y + 51.5f * s }, (Vector2){ x + 21.5f * s, y + 49.5f * s }, 1.2f * s, (Color){ 185, 65, 65, 255 });
}
void textures_DrawSpeedBoots(int col, const ProgramPalette *pal) {

    float x = (float)col, y = 0.0f;
    float s = (float)TILESIZE / 64.0f;

    // Boot colors (swap with pal->... fields if desired)
    Color bootMain = (Color){ 160, 82, 45, 255 };   // Saddle brown leather
    Color bootDark = (Color){ 110, 50, 25, 255 };   // Sole & cuff shadow
    Color wingMain = RAYWHITE;
    Color wingTip  = SKYBLUE;

    // 1. Boot Shaft & Cuff
    DrawRectangleRounded((Rectangle){ x + 22.0f * s, y + 18.0f * s, 16.0f * s, 28.0f * s }, 0.2f, 4, bootMain);
    DrawRectangleRounded((Rectangle){ x + 20.0f * s, y + 16.0f * s, 20.0f * s, 6.0f * s }, 0.3f, 4, bootDark);

    // 2. Boot Foot & Rounded Toe
    DrawRectangleRounded((Rectangle){ x + 22.0f * s, y + 38.0f * s, 28.0f * s, 12.0f * s }, 0.3f, 4, bootMain);
    DrawCircleV((Vector2){ x + 50.0f * s, y + 44.0f * s }, 6.0f * s, bootMain);

    // 3. Boot Sole & Heel
    DrawRectangleRounded((Rectangle){ x + 21.0f * s, y + 48.0f * s, 33.0f * s, 4.0f * s }, 0.4f, 4, bootDark);
    DrawRectangle((int)(x + 22.0f * s), (int)(y + 46.0f * s), (int)(9.0f * s), (int)(6.0f * s), bootDark);

    // 4. Wing (3 swept feathers pointing top-left, counter-clockwise winding)
    // Top feather
    DrawTriangle(
        (Vector2){ x + 26.0f * s, y + 26.0f * s },
        (Vector2){ x + 6.0f * s,  y + 12.0f * s },
        (Vector2){ x + 22.0f * s, y + 32.0f * s },
        wingTip
    );
    // Middle feather
    DrawTriangle(
        (Vector2){ x + 26.0f * s, y + 28.0f * s },
        (Vector2){ x + 8.0f * s,  y + 22.0f * s },
        (Vector2){ x + 23.0f * s, y + 36.0f * s },
        wingMain
    );
    // Bottom feather
    DrawTriangle(
        (Vector2){ x + 26.0f * s, y + 32.0f * s },
        (Vector2){ x + 12.0f * s, y + 32.0f * s },
        (Vector2){ x + 24.0f * s, y + 40.0f * s },
        wingTip
    );
}