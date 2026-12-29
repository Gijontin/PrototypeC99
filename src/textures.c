#include "textures.h"
#include "UI.h"

Texture2D t2d_cheese;
Texture2D t2d_speedBuff;
Texture2D t2d_daBomb;

RenderTexture2D PG_canvas;
const RenderTexture2D *PG_currentTextureAtlas;

//prototype declarations:
void textures_DrawNone(int col, const ProgramPalette *pal);
void textures_DrawSword(int col, const ProgramPalette *pal);
void textures_DrawAxe(int col, const ProgramPalette *pal);
void textures_DrawWall(int col, const ProgramPalette *pal);
void textures_DrawBomb(int col, const ProgramPalette *pal);
void textures_DrawCheese(int col, const ProgramPalette *pal);
void textures_DrawPotion(int col, const ProgramPalette *pal);
void textures_DrawKeith(int col, const ProgramPalette *pal);
void textures_DrawSpeedBoots(int col, const ProgramPalette *pal);
void textures_DrawBush(int col, const ProgramPalette *pal);
void textures_DrawRaccoon(int col, const ProgramPalette *pal);
void textures_DrawHedgeWall_H(int col, const ProgramPalette *pal);
void textures_DrawHedgeWall_V(int col, const ProgramPalette *pal);
void textures_DrawHedgeWall_P(int col, const ProgramPalette *pal);
void textures_DrawHedgeWall_X(int col, const ProgramPalette *pal);
void textures_DrawHedgeWall_EC_U(int col, const ProgramPalette *pal);
void textures_DrawHedgeWall_EC_S(int col, const ProgramPalette *pal);
void textures_DrawHedgeWall_T_U(int col, const ProgramPalette *pal);
void textures_DrawHedgeWall_T_S(int col, const ProgramPalette *pal);
void textures_DrawHedgeWall_C_TL(int col, const ProgramPalette *pal);
void textures_DrawHedgeWall_C_TR(int col, const ProgramPalette *pal);
void textures_DrawHedgeWall_C_BL(int col, const ProgramPalette *pal);
void textures_DrawHedgeWall_C_BR(int col, const ProgramPalette *pal);
void textures_DrawBoulder_01(int col, const ProgramPalette *pal); // Classic broad 2.5D boulder
void textures_DrawBoulder_02(int col, const ProgramPalette *pal); // Moss-draped boulder
void textures_DrawBoulder_03(int col, const ProgramPalette *pal); // Tall cracked boulder + front grass tufts
void textures_DrawBoulder_04(int col, const ProgramPalette *pal); // Twin rock cluster + moss & grass
void textures_DrawCherryPie(int col, const ProgramPalette *pal);
void textures_DrawGrass_01(int col, const ProgramPalette *pal);
void textures_DrawGrass_02(int col, const ProgramPalette *pal);
void textures_DrawGrass_03(int col, const ProgramPalette *pal);




//static const should make it read-only
static const procedurallyGeneratedTexture TileTextureFn[] = {
    textures_DrawNone,
    textures_DrawWall,
    textures_DrawSword,
    textures_DrawAxe,
    textures_DrawBomb,
    textures_DrawArrow,
    textures_DrawCheese,
    textures_DrawPotion,
    textures_DrawKeith,
    textures_DrawSpeedBoots,
    textures_DrawMaleCharacter,
    textures_DrawFemaleCharacter,
    textures_DrawBush,
    textures_DrawRaccoon,
    textures_DrawHedgeWall_H,
    textures_DrawHedgeWall_V,
    textures_DrawHedgeWall_P,
    textures_DrawHedgeWall_X,
    textures_DrawHedgeWall_EC_U,
    textures_DrawHedgeWall_EC_S,
    textures_DrawHedgeWall_T_U,
    textures_DrawHedgeWall_T_S,
    textures_DrawHedgeWall_C_TL,
    textures_DrawHedgeWall_C_TR,
    textures_DrawHedgeWall_C_BL,
    textures_DrawHedgeWall_C_BR,
    textures_DrawBoulder_01,
    textures_DrawBoulder_02,
    textures_DrawBoulder_03,
    textures_DrawBoulder_04,
    textures_DrawCherryPie,
    textures_DrawGrass_01,
    textures_DrawGrass_02,
    textures_DrawGrass_03,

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
    // t2d_cheese    = LoadTexture("C:/Users/Admin/Projects/Prototype_C99/assets/cheese.png");
    // t2d_speedBuff = LoadTexture("C:/Users/Admin/Projects/Prototype_C99/assets/speed_potion.png");
    // t2d_daBomb    = LoadTexture("C:/Users/Admin/Projects/Prototype_C99/assets/daBomb.png");

    //relative paths instead
    t2d_cheese    = LoadTexture("assets/cheese.png");
    t2d_speedBuff = LoadTexture("assets/speed_potion.png");
    t2d_daBomb    = LoadTexture("assets/daBomb.png");
}

void textures_DInit() {
    UnloadTexture(t2d_cheese);
    UnloadTexture(t2d_speedBuff);

    UnloadRenderTexture(PG_canvas);
}

void textures_DrawNone(int col, const ProgramPalette *pal) {
    float x = col, y = 0.0f;
    float s = (float)TILESIZE / 64.0f;
}
void textures_DrawSword(int col, const ProgramPalette *pal) {
// GOOGLE LLM: x, y = top-left corner of the 64x64 icon bounding box; c = silhouette color
    float x = col, y = 0.0f;
    float s = (float)TILESIZE / 64.0f; //original "drawing" size is 64px so 's' acts as autoscaler if "TILESIZE" is changed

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
void textures_DrawAxe(int col, const ProgramPalette *pal) {
    (void)pal; // Unused in standalone color mode, matching signature
    float x = (float)col, y = 0.0f;
    float s = (float)TILESIZE / 64.0f; // Original "drawing" size is 64px

    // Palette
    Color cWood       = (Color){ 135,  85,  45, 255 }; // Warm oak handle
    Color cWoodDark   = (Color){  85,  50,  25, 255 }; // Dark leather grip
    Color cSteel      = (Color){ 150, 160, 180, 255 }; // Polished blade steel
    Color cSteelDark  = (Color){  90, 100, 125, 255 }; // Socket / shadowed steel
    Color cSteelLight = (Color){ 220, 230, 245, 255 }; // Sharpened edge highlight
    Color cIron       = (Color){  55,  55,  70, 255 }; // Dark iron fittings

    // 1. Handle (wooden shaft)
    DrawRectangleRec((Rectangle){ x + 29.0f * s, y + 18.0f * s, 6.0f * s, 42.0f * s }, cWood);

    // 2. Leather grip wrap (lower half of handle — slightly wider than shaft)
    DrawRectangleRec((Rectangle){ x + 28.5f * s, y + 44.0f * s, 7.0f * s, 14.0f * s }, cWoodDark);

    // 3. Bottom iron cap
    DrawRectangleRec((Rectangle){ x + 29.0f * s, y + 58.0f * s, 6.0f * s, 2.0f * s }, cIron);

    // 4. Top spike (battle-axe peak above socket, CCW winding)
    DrawTriangle((Vector2){ x + 32.0f * s, y + 8.0f * s },
                 (Vector2){ x + 27.0f * s, y + 16.0f * s },
                 (Vector2){ x + 37.0f * s, y + 16.0f * s }, cIron);

    // 5. Blade socket (metal housing where blade attaches)
    DrawRectangleRec((Rectangle){ x + 26.0f * s, y + 14.0f * s, 12.0f * s, 8.0f * s }, cSteelDark);

    // 6. Main flared bearded blade (upper flare + lower beard, CCW winding)
    // Upper flare: socket top (38, 14) -> top tip (53, 9) -> bottom beard tip (53, 30)
    DrawTriangle((Vector2){ x + 38.0f * s, y + 14.0f * s },
                 (Vector2){ x + 53.0f * s, y + 30.0f * s },
                 (Vector2){ x + 53.0f * s, y +  9.0f * s }, cSteel);
    // Lower beard: socket top (38, 14) -> socket bottom (38, 22) -> bottom beard tip (53, 30)
    DrawTriangle((Vector2){ x + 38.0f * s, y + 14.0f * s },
                 (Vector2){ x + 38.0f * s, y + 22.0f * s },
                 (Vector2){ x + 53.0f * s, y + 30.0f * s }, cSteel);

    // Curved outer cutting edge (sector protruding to the right)
    DrawCircleSector((Vector2){ x + 46.0f * s, y + 19.5f * s }, 11.8f * s, -62.0f, 62.0f, 16, cSteel);

    // 7. Sharpened edge bevel highlight along the outer curve
    DrawCircleSector((Vector2){ x + 46.0f * s, y + 19.5f * s }, 11.8f * s, -58.0f, 58.0f, 16, cSteelLight);
    // Mask inner steel back over the sector to leave a clean 2.5px sharp bevel
    DrawCircleSector((Vector2){ x + 44.0f * s, y + 19.5f * s }, 11.2f * s, -65.0f, 65.0f, 16, cSteel);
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
    float s = TILESIZE / 64.0f;
    DrawCircleV((Vector2){ x + 32.0f * s, y + 38.5f * s }, 21.5f * s, (Color){ 0, 0, 0, 255 });
    DrawCircleV((Vector2){ x + 40.0f * s, y + 32.0f * s }, 8.0f * s, (Color){ 39, 37, 37, 255 });
    DrawCircleV((Vector2){ x + 43.5f * s, y + 32.0f * s }, 3.5f * s, (Color){ 255, 255, 255, 255 });
    DrawRectangleRec((Rectangle){ x + 27.0f * s, y + 12.0f * s, 10.0f * s, 8.0f * s }, (Color){ 0, 0, 0, 255 });
    DrawRectangleRec((Rectangle){ x + 30.0f * s, y + 6.0f * s, 4.0f * s, 6.0f * s }, (Color){ 84, 58, 29, 255 });
    DrawCircleV((Vector2){ x + 35.0f * s, y + 6.5f * s }, 2.5f * s, (Color){ 255, 255, 0, 255 });
    DrawCircleV((Vector2){ x + 30.0f * s, y + 8.0f * s }, 3.0f * s, (Color){ 255, 255, 0, 255 });
    DrawCircleV((Vector2){ x + 32.0f * s, y + 4.5f * s }, 2.0f * s, (Color){ 255, 255, 0, 255 });
    DrawTriangle((Vector2){ x + 33.5f * s, y + 6.0f * s }, (Vector2){ x + 30.0f * s, y + 11.0f * s }, (Vector2){ x + 37.0f * s, y + 11.0f * s }, (Color){ 255, 0, 0, 255 });
    DrawTriangle((Vector2){ x + 28.0f * s, y + 2.0f * s }, (Vector2){ x + 25.0f * s, y + 11.0f * s }, (Vector2){ x + 31.0f * s, y + 11.0f * s }, (Color){ 255, 0, 0, 255 });
    DrawTriangle((Vector2){ x + 34.0f * s, y + 2.0f * s }, (Vector2){ x + 32.0f * s, y + 5.0f * s }, (Vector2){ x + 36.0f * s, y + 5.0f * s }, (Color){ 255, 0, 0, 255 });

}
void textures_DrawCheese(int col, const ProgramPalette *pal) {
    float x = col, y = 0.0f;
    float s = (float)TILESIZE / 64.0f; //original "drawing" size is 64px so 's' acts as autoscaler if "TILESIZE" is changed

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
    float s = (float)TILESIZE / 64.0f; //original "drawing" size is 64px so 's' acts as autoscaler if "TILESIZE" is changed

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
    float s = (float)TILESIZE / 64.0f; //original "drawing" size is 64px so 's' acts as autoscaler if "TILESIZE" is changed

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
    float s = (float)TILESIZE / 64.0f; //original "drawing" size is 64px so 's' acts as autoscaler if "TILESIZE" is changed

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
void textures_DrawMaleCharacter(int col, const ProgramPalette *pal) {
    (void)pal; // Unused in standalone color mode, matching signature
    float x = (float)col, y = 0.0f;
    float s = (float)TILESIZE / 64.0f; // Original "drawing" size is 64px

    // Palette definitions (base tones + shading + highlights)
    Color cHair      = (Color){ 65, 42, 28, 255 };     // Dark chestnut hair
    Color cHairHi    = (Color){ 95, 65, 45, 255 };     // Hair highlight
    Color cSkin      = (Color){ 235, 185, 145, 255 };  // Warm skin tone
    Color cSkinShd   = (Color){ 200, 145, 105, 255 };  // Neck/jaw shadow
    Color cEye       = (Color){ 30, 35, 45, 255 };     // Eyes & brows
    Color cTunic     = (Color){ 55, 105, 165, 255 };   // Cobalt adventurer tunic
    Color cTunicShd  = (Color){ 35, 70, 120, 255 };    // Tunic side/sleeve shading
    Color cBelt      = (Color){ 95, 60, 35, 255 };     // Leather belt
    Color cBuckle    = (Color){ 230, 190, 65, 255 };   // Brass belt buckle
    Color cPants     = (Color){ 60, 65, 80, 255 };     // Dark slate trousers
    Color cBoots     = (Color){ 75, 48, 30, 255 };     // Sturdy leather boots

    // 1. Boots (drawn behind legs for clean overlap)
    DrawRectangleRounded((Rectangle){ x + 21.0f * s, y + 53.0f * s, 9.0f * s, 7.0f * s }, 0.3f, 4, cBoots);
    DrawRectangleRounded((Rectangle){ x + 34.0f * s, y + 53.0f * s, 9.0f * s, 7.0f * s }, 0.3f, 4, cBoots);

    // 2. Trousers / Legs
    DrawRectangleRec((Rectangle){ x + 22.0f * s, y + 43.0f * s, 8.0f * s, 11.0f * s }, cPants);
    DrawRectangleRec((Rectangle){ x + 34.0f * s, y + 43.0f * s, 8.0f * s, 11.0f * s }, cPants);

    // 3. Arms & Hands (layered behind torso edges)
    DrawRectangleRounded((Rectangle){ x + 14.0f * s, y + 26.0f * s, 6.5f * s, 14.0f * s }, 0.4f, 4, cTunicShd);
    DrawRectangleRounded((Rectangle){ x + 43.5f * s, y + 26.0f * s, 6.5f * s, 14.0f * s }, 0.4f, 4, cTunicShd);
    DrawCircleV((Vector2){ x + 17.2f * s, y + 41.0f * s }, 2.8f * s, cSkin);
    DrawCircleV((Vector2){ x + 46.8f * s, y + 41.0f * s }, 2.8f * s, cSkin);

    // 4. Torso (Tunic + V-neck collar + Belt)
    DrawRectangleRounded((Rectangle){ x + 19.0f * s, y + 25.0f * s, 26.0f * s, 19.0f * s }, 0.25f, 6, cTunic);
    // Subtle torso side shading
    DrawRectangleRec((Rectangle){ x + 19.0f * s, y + 28.0f * s, 3.0f * s, 14.0f * s }, cTunicShd);
    DrawRectangleRec((Rectangle){ x + 42.0f * s, y + 28.0f * s, 3.0f * s, 14.0f * s }, cTunicShd);
    // V-neck collar cutout
    DrawTriangle(
        (Vector2){ x + 27.0f * s, y + 25.0f * s },
        (Vector2){ x + 32.0f * s, y + 31.0f * s },
        (Vector2){ x + 37.0f * s, y + 25.0f * s },
        cSkinShd
    );
    // Leather belt & brass buckle
    DrawRectangleRec((Rectangle){ x + 19.0f * s, y + 39.0f * s, 26.0f * s, 4.0f * s }, cBelt);
    DrawRectangleLinesEx((Rectangle){ x + 29.5f * s, y + 38.5f * s, 5.0f * s, 5.0f * s }, 1.2f * s, cBuckle);

    // 5. Neck & Chin Shadow
    DrawRectangleRec((Rectangle){ x + 28.5f * s, y + 21.0f * s, 7.0f * s, 5.0f * s }, cSkinShd);

    // 6. Head & Ears
    DrawCircleV((Vector2){ x + 22.5f * s, y + 15.5f * s }, 2.2f * s, cSkinShd); // Left ear
    DrawCircleV((Vector2){ x + 41.5f * s, y + 15.5f * s }, 2.2f * s, cSkinShd); // Right ear
    DrawRectangleRounded((Rectangle){ x + 23.0f * s, y + 7.0f * s, 18.0f * s, 16.5f * s }, 0.45f, 8, cSkin);

    // 7. Facial Features (Eyes & Eyebrows)
    DrawRectangleRec((Rectangle){ x + 26.5f * s, y + 12.5f * s, 3.5f * s, 1.2f * s }, cEye); // Left brow
    DrawRectangleRec((Rectangle){ x + 34.0f * s, y + 12.5f * s, 3.5f * s, 1.2f * s }, cEye); // Right brow
    DrawCircleV((Vector2){ x + 28.2f * s, y + 15.2f * s }, 1.3f * s, cEye);                  // Left eye
    DrawCircleV((Vector2){ x + 35.8f * s, y + 15.2f * s }, 1.3f * s, cEye);                  // Right eye

    // 8. Hair (Top cap, sideburns, and fringe)
    DrawCircleSector((Vector2){ x + 32.0f * s, y + 11.5f * s }, 10.2f * s, 180.0f, 360.0f, 16, cHair);
    DrawRectangleRec((Rectangle){ x + 22.2f * s, y + 10.0f * s, 2.5f * s, 5.5f * s }, cHair); // Left sideburn
    DrawRectangleRec((Rectangle){ x + 39.3f * s, y + 10.0f * s, 2.5f * s, 5.5f * s }, cHair); // Right sideburn
    // Stylized front hair tuft
    DrawTriangle(
        (Vector2){ x + 25.0f * s, y + 9.0f * s },
        (Vector2){ x + 29.0f * s, y + 12.0f * s },
        (Vector2){ x + 34.0f * s, y + 8.5f * s },
        cHair
    );
    // Hair specular highlight
    DrawCircleSector((Vector2){ x + 30.0f * s, y + 9.5f * s }, 6.5f * s, 200.0f, 260.0f, 8, cHairHi);
}
void textures_DrawFemaleCharacter(int col, const ProgramPalette *pal) {
    (void)pal; // Unused in standalone color mode, matching signature
    float x = (float)col, y = 0.0f;
    float s = (float)TILESIZE / 64.0f; // Original "drawing" size is 64px

    // Palette definitions (base tones + shading + highlights)
    Color cHair      = (Color){ 235, 195, 75, 255 };   // Golden blonde hair
    Color cHairShd   = (Color){ 195, 150, 45, 255 };   // Back hair / shadow depth
    Color cHairHi    = (Color){ 255, 235, 145, 255 };  // Blonde specular highlight
    Color cSkin      = (Color){ 242, 195, 160, 255 };  // Warm fair skin
    Color cSkinShd   = (Color){ 210, 155, 120, 255 };  // Neck/chin shadow
    Color cBlush     = (Color){ 235, 145, 145, 160 };  // Subtle cheek blush
    Color cEye       = (Color){ 35, 45, 65, 255 };     // Eyes & lashes
    Color cTunic     = (Color){ 165, 55, 95, 255 };    // Crimson-berry tunic
    Color cTunicShd  = (Color){ 120, 35, 68, 255 };    // Bodice & skirt shading
    Color cBelt      = (Color){ 85, 52, 32, 255 };     // Fitted leather belt
    Color cBuckle    = (Color){ 235, 195, 70, 255 };   // Gold clasp
    Color cBoots     = (Color){ 75, 48, 30, 255 };     // Fitted leather boots

    // 1. Long Back Hair (drawn first so torso and shoulders overlap it)
    DrawRectangleRounded((Rectangle){ x + 19.0f * s, y + 11.0f * s, 26.0f * s, 26.0f * s }, 0.45f, 8, cHairShd);
    // Tapered hair tips behind waist
    DrawTriangle(
        (Vector2){ x + 19.5f * s, y + 32.0f * s },
        (Vector2){ x + 23.0f * s, y + 41.0f * s },
        (Vector2){ x + 26.5f * s, y + 32.0f * s },
        cHairShd
    );
    DrawTriangle(
        (Vector2){ x + 37.5f * s, y + 32.0f * s },
        (Vector2){ x + 41.0f * s, y + 41.0f * s },
        (Vector2){ x + 44.5f * s, y + 32.0f * s },
        cHairShd
    );

    // 2. Slim Legs & Fitted Boots
    DrawRectangleRec((Rectangle){ x + 24.5f * s, y + 44.0f * s, 5.5f * s, 8.0f * s }, cSkinShd);
    DrawRectangleRec((Rectangle){ x + 34.0f * s, y + 44.0f * s, 5.5f * s, 8.0f * s }, cSkinShd);
    DrawRectangleRounded((Rectangle){ x + 24.0f * s, y + 49.0f * s, 6.5f * s, 11.0f * s }, 0.3f, 4, cBoots);
    DrawRectangleRounded((Rectangle){ x + 33.5f * s, y + 49.0f * s, 6.5f * s, 11.0f * s }, 0.3f, 4, cBoots);

    // 3. Slender Arms & Hands (angled slightly outward from narrower shoulders)
    DrawRectangleRounded((Rectangle){ x + 16.5f * s, y + 25.5f * s, 5.0f * s, 13.5f * s }, 0.45f, 4, cSkin);
    DrawRectangleRounded((Rectangle){ x + 42.5f * s, y + 25.5f * s, 5.0f * s, 13.5f * s }, 0.45f, 4, cSkin);
    // Short puffed cap sleeves
    DrawCircleV((Vector2){ x + 19.5f * s, y + 26.5f * s }, 3.4f * s, cTunicShd);
    DrawCircleV((Vector2){ x + 44.5f * s, y + 26.5f * s }, 3.4f * s, cTunicShd);

    // 4. Hourglass Torso & Flared Tunic Skirt
    // Upper bust/chest curves
    DrawCircleV((Vector2){ x + 27.5f * s, y + 29.0f * s }, 5.5f * s, cTunic);
    DrawCircleV((Vector2){ x + 36.5f * s, y + 29.0f * s }, 5.5f * s, cTunic);
    // Tapered waist core
    DrawRectangleRec((Rectangle){ x + 24.5f * s, y + 26.0f * s, 15.0f * s, 11.0f * s }, cTunic);
    // Subtle bust/under-bust contour shadow
    DrawCircleSector((Vector2){ x + 27.5f * s, y + 30.0f * s }, 4.8f * s, 20.0f, 160.0f, 10, cTunicShd);
    DrawCircleSector((Vector2){ x + 36.5f * s, y + 30.0f * s }, 4.8f * s, 20.0f, 160.0f, 10, cTunicShd);

    // Flared hips / tunic skirt (trapezoid built from center rect + angled side triangles)
    DrawRectangleRec((Rectangle){ x + 24.5f * s, y + 36.0f * s, 15.0f * s, 10.0f * s }, cTunic);
    DrawTriangle(
        (Vector2){ x + 24.5f * s, y + 36.0f * s },
        (Vector2){ x + 19.5f * s, y + 46.0f * s },
        (Vector2){ x + 24.5f * s, y + 46.0f * s },
        cTunicShd
    );
    DrawTriangle(
        (Vector2){ x + 39.5f * s, y + 36.0f * s },
        (Vector2){ x + 39.5f * s, y + 46.0f * s },
        (Vector2){ x + 44.5f * s, y + 46.0f * s },
        cTunicShd
    );

    // Sweetheart / open neckline
    DrawTriangle(
        (Vector2){ x + 27.5f * s, y + 25.0f * s },
        (Vector2){ x + 32.0f * s, y + 30.0f * s },
        (Vector2){ x + 36.5f * s, y + 25.0f * s },
        cSkin
    );

    // Cinched waist belt & gold clasp
    DrawRectangleRec((Rectangle){ x + 24.2f * s, y + 34.5f * s, 15.6f * s, 3.0f * s }, cBelt);
    DrawCircleV((Vector2){ x + 32.0f * s, y + 36.0f * s }, 2.0f * s, cBuckle);

    // 5. Slender Neck
    DrawRectangleRec((Rectangle){ x + 29.2f * s, y + 21.0f * s, 5.6f * s, 5.0f * s }, cSkinShd);

    // 6. Head (slightly softer, tapered chin)
    DrawRectangleRounded((Rectangle){ x + 24.0f * s, y + 7.5f * s, 16.0f * s, 15.5f * s }, 0.55f, 8, cSkin);

    // 7. Facial Features (Eyes, Lashes, & Soft Blush)
    DrawCircleV((Vector2){ x + 26.8f * s, y + 17.5f * s }, 1.6f * s, cBlush); // Left cheek
    DrawCircleV((Vector2){ x + 37.2f * s, y + 17.5f * s }, 1.6f * s, cBlush); // Right cheek
    DrawCircleV((Vector2){ x + 28.5f * s, y + 15.2f * s }, 1.4f * s, cEye);   // Left eye
    DrawCircleV((Vector2){ x + 35.5f * s, y + 15.2f * s }, 1.4f * s, cEye);   // Right eye
    // Subtle upper lash flicks
    DrawRectangleRec((Rectangle){ x + 26.6f * s, y + 13.8f * s, 2.5f * s, 0.9f * s }, cEye);
    DrawRectangleRec((Rectangle){ x + 34.9f * s, y + 13.8f * s, 2.5f * s, 0.9f * s }, cEye);

    // 8. Front Hair Crown, Side Locks & Highlights
    DrawCircleSector((Vector2){ x + 32.0f * s, y + 12.0f * s }, 9.6f * s, 180.0f, 360.0f, 16, cHair);
    // Swept side bangs framing the face
    DrawTriangle(
        (Vector2){ x + 22.5f * s, y + 11.0f * s },
        (Vector2){ x + 23.0f * s, y + 20.0f * s },
        (Vector2){ x + 28.5f * s, y + 11.0f * s },
        cHair
    );
    DrawTriangle(
        (Vector2){ x + 35.5f * s, y + 11.0f * s },
        (Vector2){ x + 41.0f * s, y + 20.0f * s },
        (Vector2){ x + 41.5f * s, y + 11.0f * s },
        cHair
    );
    // Front shoulder-length locks cascading over chest
    DrawRectangleRounded((Rectangle){ x + 21.2f * s, y + 15.0f * s, 3.6f * s, 18.0f * s }, 0.5f, 4, cHair);
    DrawRectangleRounded((Rectangle){ x + 39.2f * s, y + 15.0f * s, 3.6f * s, 18.0f * s }, 0.5f, 4, cHair);

    // Blonde crown specular highlight
    DrawCircleSector((Vector2){ x + 30.5f * s, y + 10.0f * s }, 6.2f * s, 200.0f, 265.0f, 8, cHairHi);
}
void textures_DrawArrow(int col, const ProgramPalette *pal) {
    float x = col, y = 0.0f;
    float s = TILESIZE / 64.0f;
    DrawRectangleRec((Rectangle){ x + 32.0f * s, y + 8.0f * s, 2.0f * s, 50.0f * s }, (Color){ 103, 64, 9, 255 });
    DrawRectangleRec((Rectangle){ x + 34.0f * s, y + 51.0f * s, 1.0f * s, 10.0f * s }, (Color){ 255, 0, 0, 255 });
    DrawRectangleRec((Rectangle){ x + 31.0f * s, y + 51.0f * s, 1.0f * s, 10.0f * s }, (Color){ 255, 0, 0, 255 });
    DrawRectangleRec((Rectangle){ x + 35.0f * s, y + 53.0f * s, 1.0f * s, 7.0f * s }, (Color){ 255, 0, 0, 255 });
    DrawRectangleRec((Rectangle){ x + 30.0f * s, y + 53.0f * s, 1.0f * s, 7.0f * s }, (Color){ 255, 0, 0, 255 });
    DrawTriangle((Vector2){ x + 33.0f * s, y + 1.0f * s }, (Vector2){ x + 30.0f * s, y + 9.0f * s }, (Vector2){ x + 36.0f * s, y + 9.0f * s }, (Color){ 128, 128, 128, 255 });
}
void textures_DrawBush(int col, const ProgramPalette *pal) {
    (void)pal; // Unused in standalone color mode, matching signature
    float x = (float)col, y = 0.0f;
    float s = (float)TILESIZE / 64.0f; // Original "drawing" size is 64px

    // Palette definitions (matching warm saturation & contrast of character tile)
    Color cGroundShd = (Color){ 25, 35, 30, 110 };      // Soft ambient ground shadow
    Color cStem      = (Color){ 75, 48, 30, 255 };      // Woody base twigs
    Color cLeafDeep  = (Color){ 32, 72, 46, 255 };      // Deep interior / bottom shadow
    Color cLeafMid   = (Color){ 52, 118, 65, 255 };     // Primary lush foliage green
    Color cLeafHi    = (Color){ 88, 162, 82, 255 };     // Sunlit upper-left leaf clusters
    Color cLeafSpec  = (Color){ 135, 198, 102, 255 };   // Crisp top edge highlights
    Color cBerry     = (Color){ 210, 55, 65, 255 };     // Wild red berries
    Color cBerryHi   = (Color){ 250, 145, 145, 255 };   // Berry specular dot

    // 1. Ground Contact Shadow (anchored near y=54..60 to match character boots)
    DrawEllipse((int)(x + 32.0f * s), (int)(y + 55.0f * s), 23.0f * s, 5.5f * s, cGroundShd);

    // 2. Woody Base Stems (peeking out underneath the foliage)
    DrawRectangleRec((Rectangle){ x + 28.0f * s, y + 48.0f * s, 3.5f * s, 7.0f * s }, cStem);
    DrawRectangleRec((Rectangle){ x + 33.5f * s, y + 49.0f * s, 3.0f * s, 6.0f * s }, cStem);
    DrawTriangle(
        (Vector2){ x + 24.0f * s, y + 45.0f * s },
        (Vector2){ x + 28.5f * s, y + 52.0f * s },
        (Vector2){ x + 30.0f * s, y + 50.0f * s },
        cStem
    );

    // 3. Back / Deep Shadow Foliage Silhouette (gives volume and dark crevices)
    DrawCircleV((Vector2){ x + 16.0f * s, y + 42.0f * s }, 11.0f * s, cLeafDeep); // Far left base
    DrawCircleV((Vector2){ x + 48.0f * s, y + 42.0f * s }, 11.0f * s, cLeafDeep); // Far right base
    DrawCircleV((Vector2){ x + 25.0f * s, y + 45.0f * s }, 10.5f * s, cLeafDeep); // Bottom-left underbelly
    DrawCircleV((Vector2){ x + 39.0f * s, y + 45.0f * s }, 10.5f * s, cLeafDeep); // Bottom-right underbelly
    DrawCircleV((Vector2){ x + 32.0f * s, y + 26.0f * s }, 13.0f * s, cLeafDeep); // Top crown back

    // 4. Mid-Tone Main Foliage Clusters
    DrawCircleV((Vector2){ x + 17.5f * s, y + 38.5f * s }, 9.5f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 46.5f * s, y + 38.5f * s }, 9.5f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 23.0f * s, y + 31.0f * s }, 10.5f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 41.0f * s, y + 31.5f * s }, 10.0f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 32.0f * s, y + 39.0f * s }, 11.5f * s, cLeafMid);  // Central core
    DrawCircleV((Vector2){ x + 32.0f * s, y + 25.0f * s }, 11.0f * s, cLeafMid);  // Upper crown

    // 5. Sunlit Upper-Left Leaf Clusters (matching top-left light source)
    DrawCircleV((Vector2){ x + 22.5f * s, y + 28.5f * s }, 7.5f * s, cLeafHi);
    DrawCircleV((Vector2){ x + 31.5f * s, y + 23.5f * s }, 8.5f * s, cLeafHi);
    DrawCircleV((Vector2){ x + 17.0f * s, y + 36.5f * s }, 6.5f * s, cLeafHi);
    DrawCircleV((Vector2){ x + 39.5f * s, y + 29.5f * s }, 6.5f * s, cLeafHi);
    DrawCircleV((Vector2){ x + 30.0f * s, y + 35.5f * s }, 7.0f * s, cLeafHi);

    // 6. Specular Rim Highlights (arc sectors mimicking the hair highlight technique)
    DrawCircleSector((Vector2){ x + 31.0f * s, y + 23.5f * s }, 7.5f * s, 195.0f, 275.0f, 10, cLeafSpec);
    DrawCircleSector((Vector2){ x + 22.0f * s, y + 28.5f * s }, 6.5f * s, 190.0f, 265.0f, 8, cLeafSpec);
    DrawCircleSector((Vector2){ x + 16.8f * s, y + 36.5f * s }, 5.5f * s, 185.0f, 255.0f, 8, cLeafSpec);

    // 7. Stylized Leaf Tips (breaking up the circular silhouette)
    DrawTriangle(
        (Vector2){ x + 12.0f * s, y + 31.0f * s },
        (Vector2){ x + 16.0f * s, y + 30.0f * s },
        (Vector2){ x + 15.0f * s, y + 34.0f * s },
        cLeafHi
    );
    DrawTriangle(
        (Vector2){ x + 52.0f * s, y + 33.0f * s },
        (Vector2){ x + 48.0f * s, y + 31.5f * s },
        (Vector2){ x + 48.5f * s, y + 35.5f * s },
        cLeafMid
    );
    DrawTriangle(
        (Vector2){ x + 31.0f * s, y + 12.5f * s },
        (Vector2){ x + 29.0f * s, y + 16.5f * s },
        (Vector2){ x + 33.5f * s, y + 16.5f * s },
        cLeafSpec
    );

    // 8. Wild Berry Clusters (adds visual storytelling & color contrast)
    const Vector2 berries[] = {
        { 21.0f, 35.0f }, { 23.8f, 36.5f }, // Left cluster
        { 36.5f, 27.5f }, { 39.0f, 26.0f }, // Upper-right cluster
        { 33.0f, 42.0f }, { 35.5f, 43.2f }, { 31.5f, 44.2f } // Lower-center trio
    };
    for (int i = 0; i < 7; i++) {
        float bx = x + berries[i].x * s;
        float by = y + berries[i].y * s;
        DrawCircleV((Vector2){ bx, by }, 1.6f * s, cBerry);
        DrawCircleV((Vector2){ bx - 0.5f * s, by - 0.5f * s }, 0.5f * s, cBerryHi);
    }
}
void textures_DrawRaccoon(int col, const ProgramPalette *pal) {
    (void)pal; // Unused in standalone color mode, matching signature
    float x = (float)col, y = 0.0f;
    float s = (float)TILESIZE / 64.0f; // Original "drawing" size is 64px

    // Palette definitions (cool charcoal/silver tones + warm scuffed accents)
    Color cGroundShd = (Color){ 25, 35, 30, 110 };      // Soft ambient ground shadow
    Color cFurDark   = (Color){ 68, 72, 82, 255 };      // Back/shadow fur
    Color cFurMid    = (Color){ 115, 120, 132, 255 };   // Main body & head grey
    Color cFurLight  = (Color){ 165, 170, 180, 255 };   // Top-left fur highlight
    Color cBelly     = (Color){ 215, 215, 220, 255 };   // Cheek, muzzle & belly fluff
    Color cMask      = (Color){ 32, 34, 42, 255 };      // Bandit mask, paws & tail rings
    Color cNose      = (Color){ 22, 22, 28, 255 };      // Little button nose
    Color cEyeWhite  = (Color){ 245, 245, 245, 255 };   // Eye gleam
    Color cEarInner  = (Color){ 175, 125, 130, 255 };   // Dusty pink inner ear

    // 1. Ground Contact Shadow (anchored at y=55.0f to match bush & character plane)
    DrawEllipse((int)(x + 32.0f * s), (int)(y + 55.0f * s), 20.0f * s, 5.0f * s, cGroundShd);

    // 2. Plump Ringed Tail (curling out to the right behind the body)
    DrawCircleV((Vector2){ x + 46.0f * s, y + 45.0f * s }, 7.5f * s, cFurMid);
    DrawCircleV((Vector2){ x + 50.0f * s, y + 38.0f * s }, 7.0f * s, cMask);    // Tail ring 1
    DrawCircleV((Vector2){ x + 49.0f * s, y + 31.0f * s }, 6.2f * s, cFurLight);
    DrawCircleV((Vector2){ x + 45.0f * s, y + 26.0f * s }, 5.2f * s, cMask);    // Tail ring 2
    DrawCircleV((Vector2){ x + 41.0f * s, y + 23.5f * s }, 4.0f * s, cFurMid);  // Tail tip

    // 3. Back Legs / Haunches
    DrawEllipse((int)(x + 23.0f * s), (int)(y + 49.0f * s), 6.5f * s, 5.5f * s, cFurDark);
    DrawEllipse((int)(x + 38.0f * s), (int)(y + 49.0f * s), 6.5f * s, 5.5f * s, cFurDark);

    // 4. Chubby Torso & Belly Patch
    DrawEllipse((int)(x + 31.0f * s), (int)(y + 43.0f * s), 13.0f * s, 11.5f * s, cFurMid);
    DrawCircleSector((Vector2){ x + 31.0f * s, y + 43.0f * s }, 12.0f * s, 180.0f, 275.0f, 12, cFurLight);
    DrawEllipse((int)(x + 30.0f * s), (int)(y + 45.0f * s), 7.5f * s, 7.0f * s, cBelly);

    // 5. Little Bandit Paws (front paws tucked slightly inward)
    DrawCircleV((Vector2){ x + 21.0f * s, y + 54.0f * s }, 2.8f * s, cMask);
    DrawCircleV((Vector2){ x + 39.0f * s, y + 54.0f * s }, 2.8f * s, cMask);
    DrawCircleV((Vector2){ x + 26.5f * s, y + 51.5f * s }, 2.6f * s, cMask);
    DrawCircleV((Vector2){ x + 33.5f * s, y + 51.5f * s }, 2.6f * s, cMask);

    // 6. Ears (Left ear slightly tilted & notched for that "scuffed" charm)
    DrawTriangle(
        (Vector2){ x + 16.0f * s, y + 17.5f * s },
        (Vector2){ x + 19.5f * s, y + 27.0f * s },
        (Vector2){ x + 26.5f * s, y + 23.0f * s },
        cFurMid
    );
    DrawTriangle(
        (Vector2){ x + 18.2f * s, y + 19.8f * s },
        (Vector2){ x + 20.5f * s, y + 25.5f * s },
        (Vector2){ x + 24.5f * s, y + 23.0f * s },
        cEarInner
    );
    // Scuffed ear notch cutout (background-colored chip on left ear edge)
    DrawCircleV((Vector2){ x + 17.0f * s, y + 21.5f * s }, 1.2f * s, (Color){ 0, 0, 0, 0 });

    // Right ear (perky)
    DrawTriangle(
        (Vector2){ x + 44.5f * s, y + 16.0f * s },
        (Vector2){ x + 34.5f * s, y + 23.0f * s },
        (Vector2){ x + 42.0f * s, y + 27.5f * s },
        cFurDark
    );
    DrawTriangle(
        (Vector2){ x + 42.5f * s, y + 18.5f * s },
        (Vector2){ x + 36.5f * s, y + 23.0f * s },
        (Vector2){ x + 41.0f * s, y + 25.8f * s },
        cEarInner
    );

    // 7. Head & Scruffy Cheek Tufts
    DrawEllipse((int)(x + 30.5f * s), (int)(y + 30.0f * s), 13.5f * s, 10.5f * s, cFurMid);
    // Scruffy cheek triangles
    DrawTriangle(
        (Vector2){ x + 14.5f * s, y + 32.0f * s },
        (Vector2){ x + 20.0f * s, y + 28.0f * s },
        (Vector2){ x + 20.0f * s, y + 35.0f * s },
        cFurLight
    );
    DrawTriangle(
        (Vector2){ x + 46.5f * s, y + 32.5f * s },
        (Vector2){ x + 41.0f * s, y + 28.0f * s },
        (Vector2){ x + 41.0f * s, y + 35.5f * s },
        cFurMid
    );
    // Top-of-head messy hair tuft
    DrawTriangle(
        (Vector2){ x + 28.0f * s, y + 17.5f * s },
        (Vector2){ x + 29.0f * s, y + 21.0f * s },
        (Vector2){ x + 32.5f * s, y + 20.5f * s },
        cFurLight
    );

    // 8. Bandit Eye Mask & White Eyebrows
    DrawEllipse((int)(x + 24.5f * s), (int)(y + 30.0f * s), 5.2f * s, 4.2f * s, cMask);
    DrawEllipse((int)(x + 36.5f * s), (int)(y + 30.0f * s), 5.2f * s, 4.2f * s, cMask);
    // Little pale brow spots above mask
    DrawCircleV((Vector2){ x + 25.5f * s, y + 24.8f * s }, 1.4f * s, cBelly);
    DrawCircleV((Vector2){ x + 35.5f * s, y + 24.8f * s }, 1.4f * s, cBelly);

    // 9. Slightly Derpy / Wide Eyes (one pupil slightly higher for scuffed energy)
    DrawCircleV((Vector2){ x + 25.0f * s, y + 30.0f * s }, 2.3f * s, cNose);
    DrawCircleV((Vector2){ x + 36.0f * s, y + 30.2f * s }, 2.3f * s, cNose);
    DrawCircleV((Vector2){ x + 24.3f * s, y + 29.2f * s }, 0.9f * s, cEyeWhite); // Left gleam
    DrawCircleV((Vector2){ x + 35.4f * s, y + 29.6f * s }, 0.8f * s, cEyeWhite); // Right gleam

    // 10. Snout, Button Nose & Crooked Whiskers
    DrawEllipse((int)(x + 30.5f * s), (int)(y + 34.5f * s), 5.5f * s, 4.0f * s, cBelly);
    DrawEllipse((int)(x + 30.5f * s), (int)(y + 33.2f * s), 2.4f * s, 1.6f * s, cNose);
    DrawCircleV((Vector2){ x + 29.8f * s, y + 32.7f * s }, 0.5f * s, cEyeWhite); // Nose shine

    // Crooked whiskers
    DrawLineEx((Vector2){ x + 24.0f * s, y + 34.5f * s }, (Vector2){ x + 17.5f * s, y + 33.5f * s }, 1.0f * s, cFurDark);
    DrawLineEx((Vector2){ x + 24.0f * s, y + 36.0f * s }, (Vector2){ x + 18.0f * s, y + 37.5f * s }, 1.0f * s, cFurDark);
    DrawLineEx((Vector2){ x + 37.0f * s, y + 34.5f * s }, (Vector2){ x + 43.5f * s, y + 32.8f * s }, 1.0f * s, cFurDark);
    DrawLineEx((Vector2){ x + 37.0f * s, y + 36.0f * s }, (Vector2){ x + 42.5f * s, y + 37.8f * s }, 1.0f * s, cFurDark);
}
void textures_DrawHedgeWall_H(int col, const ProgramPalette *pal) {
    (void)pal; // Unused in standalone color mode, matching signature
    float x = (float)col, y = 0.0f;
    float s = (float)TILESIZE / 64.0f; // Original "drawing" size is 64px

    // Palette definitions
    Color cGroundShd = (Color){ 20, 28, 24, 130 };      // Heavy base contact shadow
    Color cWoodDark  = (Color){ 58, 38, 26, 255 };      // Thick gnarled bramble roots/vines
    Color cWoodMid   = (Color){ 88, 58, 38, 255 };      // Woody vine highlights
    Color cWallFront = (Color){ 24, 54, 36, 255 };      // Shaded vertical front face (2.5D depth)
    Color cLeafDeep  = (Color){ 32, 74, 46, 255 };      // Interior foliage shadow
    Color cLeafMid   = (Color){ 48, 108, 60, 255 };     // Main hedge foliage green
    Color cLeafHi    = (Color){ 82, 152, 76, 255 };     // Top sunlit canopy clusters
    Color cLeafSpec  = (Color){ 126, 188, 96, 255 };    // Crisp upper rim highlights
    Color cThorn     = (Color){ 195, 180, 150, 255 };   // Pale woody thorns

    // 1. Heavy Ground Shadow Bar (strictly 0..64px)
    DrawRectangleRec((Rectangle){ x, y + 54.0f * s, 64.0f * s, 7.0f * s }, cGroundShd);

    // 2. Vertical Front Face Base (strictly 0..64px wide, rounded bottom corners)
    DrawRectangleRec((Rectangle){ x, y + 26.0f * s, 64.0f * s, 26.0f * s }, cWallFront);
    DrawRectangleRounded((Rectangle){ x, y + 40.0f * s, 64.0f * s, 17.0f * s }, 0.35f, 6, cWallFront);

    // 3. Gnarled Woody Brambles & Roots at the Bottom Edge
    DrawRectangleRec((Rectangle){ x + 6.0f * s, y + 50.0f * s, 5.0f * s, 7.0f * s }, cWoodDark);
    DrawRectangleRec((Rectangle){ x + 29.0f * s, y + 49.0f * s, 6.0f * s, 8.0f * s }, cWoodDark);
    DrawRectangleRec((Rectangle){ x + 51.0f * s, y + 50.0f * s, 5.0f * s, 7.0f * s }, cWoodDark);

    // Thick diagonal bramble vine (ends match at y=47.5f on both x=0 and x=64 for seamless join)
    DrawLineEx((Vector2){ x + 0.0f * s, y + 47.5f * s }, (Vector2){ x + 22.0f * s, y + 52.0f * s }, 3.0f * s, cWoodDark);
    DrawLineEx((Vector2){ x + 22.0f * s, y + 52.0f * s }, (Vector2){ x + 46.0f * s, y + 44.0f * s }, 3.0f * s, cWoodMid);
    DrawLineEx((Vector2){ x + 46.0f * s, y + 44.0f * s }, (Vector2){ x + 64.0f * s, y + 47.5f * s }, 3.0f * s, cWoodDark);

    // 4. Shaded Front Foliage Overhang (kept inside 0..64px)
    DrawCircleSector((Vector2){ x + 0.0f * s, y + 41.0f * s }, 11.0f * s, 270.0f, 450.0f, 10, cWallFront);
    DrawCircleSector((Vector2){ x + 64.0f * s, y + 41.0f * s }, 11.0f * s, 90.0f, 270.0f, 10, cWallFront);
    DrawCircleV((Vector2){ x + 16.0f * s, y + 42.5f * s }, 11.5f * s, cWallFront);
    DrawCircleV((Vector2){ x + 33.0f * s, y + 43.0f * s }, 11.5f * s, cWallFront);
    DrawCircleV((Vector2){ x + 49.0f * s, y + 42.0f * s }, 11.5f * s, cWallFront);

    DrawCircleSector((Vector2){ x + 0.0f * s, y + 36.0f * s }, 10.5f * s, 270.0f, 450.0f, 10, cLeafDeep);
    DrawCircleSector((Vector2){ x + 64.0f * s, y + 36.0f * s }, 10.5f * s, 90.0f, 270.0f, 10, cLeafDeep);
    DrawCircleV((Vector2){ x + 15.0f * s, y + 37.0f * s }, 10.5f * s, cLeafDeep);
    DrawCircleV((Vector2){ x + 32.0f * s, y + 37.5f * s }, 11.0f * s, cLeafDeep);
    DrawCircleV((Vector2){ x + 49.0f * s, y + 36.5f * s }, 10.5f * s, cLeafDeep);

    // 5. Top Canopy Plane (Half-circles on left/right edges so nothing bleeds outside 0..64px)
    DrawCircleSector((Vector2){ x + 0.0f * s, y + 22.0f * s }, 12.0f * s, 270.0f, 450.0f, 12, cLeafMid);
    DrawCircleSector((Vector2){ x + 64.0f * s, y + 22.0f * s }, 12.0f * s, 90.0f, 270.0f, 12, cLeafMid);

    // Main upper canopy mounds (centers >= 14px from edges so radius 12.5f stays inside)
    DrawCircleV((Vector2){ x + 15.0f * s, y + 20.0f * s }, 12.5f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 32.5f * s, y + 18.5f * s }, 13.5f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 49.5f * s, y + 20.5f * s }, 12.5f * s, cLeafMid);

    // Front lip of the top canopy
    DrawCircleV((Vector2){ x + 12.0f * s, y + 27.5f * s }, 9.5f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 31.0f * s, y + 28.5f * s }, 10.0f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 51.0f * s, y + 27.5f * s }, 9.5f * s, cLeafMid);

    // 6. Sunlit Top-Left Canopy Highlights
    DrawCircleV((Vector2){ x + 13.5f * s, y + 17.5f * s }, 8.5f * s, cLeafHi);
    DrawCircleV((Vector2){ x + 31.0f * s, y + 16.0f * s }, 9.5f * s, cLeafHi);
    DrawCircleV((Vector2){ x + 48.5f * s, y + 18.0f * s }, 8.0f * s, cLeafHi);
    DrawCircleV((Vector2){ x + 28.0f * s, y + 25.5f * s }, 6.5f * s, cLeafHi);

    // Specular rim arcs on top crowns
    DrawCircleSector((Vector2){ x + 13.5f * s, y + 17.5f * s }, 7.5f * s, 195.0f, 275.0f, 8, cLeafSpec);
    DrawCircleSector((Vector2){ x + 31.0f * s, y + 16.0f * s }, 8.5f * s, 195.0f, 280.0f, 10, cLeafSpec);
    DrawCircleSector((Vector2){ x + 48.5f * s, y + 18.0f * s }, 7.0f * s, 195.0f, 270.0f, 8, cLeafSpec);

    // 7. Sharp Woody Thorns
    DrawTriangle(
        (Vector2){ x + 21.0f * s, y + 5.5f * s },
        (Vector2){ x + 19.5f * s, y + 10.5f * s },
        (Vector2){ x + 23.0f * s, y + 10.5f * s },
        cThorn
    );
    DrawTriangle(
        (Vector2){ x + 42.0f * s, y + 6.5f * s },
        (Vector2){ x + 40.5f * s, y + 11.5f * s },
        (Vector2){ x + 44.0f * s, y + 11.5f * s },
        cThorn
    );
    DrawTriangle(
        (Vector2){ x + 14.0f * s, y + 45.0f * s },
        (Vector2){ x + 12.0f * s, y + 49.0f * s },
        (Vector2){ x + 15.5f * s, y + 49.5f * s },
        cThorn
    );
    DrawTriangle(
        (Vector2){ x + 36.0f * s, y + 42.5f * s },
        (Vector2){ x + 34.5f * s, y + 46.5f * s },
        (Vector2){ x + 38.0f * s, y + 46.5f * s },
        cThorn
    );
    DrawTriangle(
        (Vector2){ x + 54.0f * s, y + 43.0f * s },
        (Vector2){ x + 52.5f * s, y + 47.0f * s },
        (Vector2){ x + 56.0f * s, y + 47.0f * s },
        cThorn
    );
}
void textures_DrawHedgeWall_V(int col, const ProgramPalette *pal) {
    (void)pal; // Unused in standalone color mode, matching signature
    float x = (float)col, y = 0.0f;
    float s = (float)TILESIZE / 64.0f; // Original "drawing" size is 64px

    // Palette definitions (identical to textures_DrawHedgeWall_H for seamless blending)
    Color cGroundShd = (Color){ 20, 28, 24, 130 };      // Ambient ground shadow
    Color cWoodDark  = (Color){ 58, 38, 26, 255 };      // Thick gnarled bramble roots/vines
    Color cWoodMid   = (Color){ 88, 58, 38, 255 };      // Woody vine highlights
    Color cWallFront = (Color){ 24, 54, 36, 255 };      // Shaded vertical side/front depth
    Color cLeafDeep  = (Color){ 32, 74, 46, 255 };      // Interior foliage shadow
    Color cLeafMid   = (Color){ 48, 108, 60, 255 };     // Main hedge foliage green
    Color cLeafHi    = (Color){ 82, 152, 76, 255 };     // Top-left sunlit canopy clusters
    Color cLeafSpec  = (Color){ 126, 188, 96, 255 };    // Crisp upper-left rim highlights
    Color cThorn     = (Color){ 195, 180, 150, 255 };   // Pale woody thorns

    // 1. Continuous Ground Contact Shadow (strictly inside 0..64px)
    DrawRectangleRec((Rectangle){ x + 10.0f * s, y, 44.0f * s, 64.0f * s }, cGroundShd);

    // 2. Vertical Side-Wall Core (darker right/bottom flank for SNES 2.5D thickness)
    DrawRectangleRec((Rectangle){ x + 13.0f * s, y, 38.0f * s, 64.0f * s }, cWallFront);

    // 3. Woody Bramble Vines Weaving Vertically Along the Flanks
    DrawLineEx((Vector2){ x + 16.0f * s, y + 0.0f * s },  (Vector2){ x + 13.5f * s, y + 24.0f * s }, 2.8f * s, cWoodDark);
    DrawLineEx((Vector2){ x + 13.5f * s, y + 24.0f * s }, (Vector2){ x + 18.0f * s, y + 48.0f * s }, 2.8f * s, cWoodMid);
    DrawLineEx((Vector2){ x + 18.0f * s, y + 48.0f * s }, (Vector2){ x + 16.0f * s, y + 64.0f * s }, 2.8f * s, cWoodDark);

    DrawLineEx((Vector2){ x + 48.0f * s, y + 0.0f * s },  (Vector2){ x + 50.5f * s, y + 32.0f * s }, 3.0f * s, cWoodDark);
    DrawLineEx((Vector2){ x + 50.5f * s, y + 32.0f * s }, (Vector2){ x + 48.0f * s, y + 64.0f * s }, 3.0f * s, cWoodDark);

    // 4. Shaded Right & Lower Foliage Underbelly (clipped inside 0..64px)
    DrawCircleSector((Vector2){ x + 43.0f * s, y + 0.0f * s },  10.5f * s, 0.0f, 180.0f, 10, cWallFront);
    DrawCircleSector((Vector2){ x + 43.0f * s, y + 64.0f * s }, 10.5f * s, 180.0f, 360.0f, 10, cWallFront);
    DrawCircleV((Vector2){ x + 43.5f * s, y + 18.0f * s }, 10.5f * s, cWallFront);
    DrawCircleV((Vector2){ x + 43.5f * s, y + 36.0f * s }, 10.5f * s, cWallFront);
    DrawCircleV((Vector2){ x + 43.0f * s, y + 51.0f * s }, 10.0f * s, cWallFront);

    DrawCircleSector((Vector2){ x + 40.0f * s, y + 0.0f * s },  10.0f * s, 0.0f, 180.0f, 10, cLeafDeep);
    DrawCircleSector((Vector2){ x + 40.0f * s, y + 64.0f * s }, 10.0f * s, 180.0f, 360.0f, 10, cLeafDeep);
    DrawCircleV((Vector2){ x + 40.5f * s, y + 16.0f * s }, 10.0f * s, cLeafDeep);
    DrawCircleV((Vector2){ x + 41.0f * s, y + 33.0f * s }, 10.5f * s, cLeafDeep);
    DrawCircleV((Vector2){ x + 40.5f * s, y + 49.0f * s }, 10.0f * s, cLeafDeep);

    // 5. Main Vertical Foliage Column (half-circles at y=0 and y=64 so nothing leaks vertically)
    DrawCircleSector((Vector2){ x + 23.0f * s, y + 0.0f * s },  11.0f * s, 0.0f, 180.0f, 12, cLeafMid);
    DrawCircleSector((Vector2){ x + 36.0f * s, y + 0.0f * s },  10.5f * s, 0.0f, 180.0f, 12, cLeafMid);
    DrawCircleSector((Vector2){ x + 23.0f * s, y + 64.0f * s }, 11.0f * s, 180.0f, 360.0f, 12, cLeafMid);
    DrawCircleSector((Vector2){ x + 36.0f * s, y + 64.0f * s }, 10.5f * s, 180.0f, 360.0f, 12, cLeafMid);

    // Interior spine clusters (centers >= 16px from y=0 and y=64 so radius <= 12 stays inside)
    DrawCircleV((Vector2){ x + 22.0f * s, y + 16.0f * s }, 11.5f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 35.0f * s, y + 18.0f * s }, 11.0f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 23.5f * s, y + 33.0f * s }, 12.0f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 35.5f * s, y + 36.0f * s }, 11.0f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 22.5f * s, y + 49.0f * s }, 11.5f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 35.0f * s, y + 51.0f * s }, 11.0f * s, cLeafMid);

    // 6. Sunlit Left-Side Canopy Highlights (clipped at y=0 and y=64)
    DrawCircleSector((Vector2){ x + 21.5f * s, y + 0.0f * s },  7.5f * s, 0.0f, 180.0f, 10, cLeafHi);
    DrawCircleSector((Vector2){ x + 21.5f * s, y + 64.0f * s }, 7.5f * s, 180.0f, 360.0f, 10, cLeafHi);
    DrawCircleV((Vector2){ x + 20.5f * s, y + 15.0f * s }, 8.0f * s, cLeafHi);
    DrawCircleV((Vector2){ x + 22.0f * s, y + 32.0f * s }, 8.5f * s, cLeafHi);
    DrawCircleV((Vector2){ x + 21.0f * s, y + 49.0f * s }, 8.0f * s, cLeafHi);
    DrawCircleV((Vector2){ x + 31.5f * s, y + 24.0f * s }, 6.5f * s, cLeafHi);
    DrawCircleV((Vector2){ x + 31.0f * s, y + 42.0f * s }, 6.5f * s, cLeafHi);

    // Crisp specular rim arcs along the sunlit left edge
    DrawCircleSector((Vector2){ x + 20.5f * s, y + 15.0f * s }, 7.2f * s, 165.0f, 250.0f, 8, cLeafSpec);
    DrawCircleSector((Vector2){ x + 22.0f * s, y + 32.0f * s }, 7.8f * s, 165.0f, 255.0f, 8, cLeafSpec);
    DrawCircleSector((Vector2){ x + 21.0f * s, y + 49.0f * s }, 7.2f * s, 165.0f, 250.0f, 8, cLeafSpec);

    // 7. Outward-Pointing Woody Thorns (left & right flanks)
    // Left edge thorns
    DrawTriangle(
        (Vector2){ x + 8.5f * s, y + 21.0f * s },
        (Vector2){ x + 13.0f * s, y + 19.5f * s },
        (Vector2){ x + 13.0f * s, y + 23.0f * s },
        cThorn
    );
    DrawTriangle(
        (Vector2){ x + 9.0f * s, y + 44.0f * s },
        (Vector2){ x + 13.5f * s, y + 42.5f * s },
        (Vector2){ x + 13.5f * s, y + 46.0f * s },
        cThorn
    );
    // Right edge thorns
    DrawTriangle(
        (Vector2){ x + 55.5f * s, y + 14.0f * s },
        (Vector2){ x + 51.0f * s, y + 12.5f * s },
        (Vector2){ x + 51.0f * s, y + 16.0f * s },
        cThorn
    );
    DrawTriangle(
        (Vector2){ x + 55.0f * s, y + 38.0f * s },
        (Vector2){ x + 50.5f * s, y + 36.5f * s },
        (Vector2){ x + 50.5f * s, y + 40.0f * s },
        cThorn
    );
}

void textures_DrawHedgeWall_P(int col, const ProgramPalette *pal) {
    (void)pal; // Unused in standalone color mode, matching signature
    float x = (float)col, y = 0.0f;
    float s = (float)TILESIZE / 64.0f; // Original "drawing" size is 64px

    // Palette definitions (identical to _H and _V)
    Color cGroundShd = (Color){ 20, 28, 24, 130 };      // Ambient ground shadow
    Color cWoodDark  = (Color){ 58, 38, 26, 255 };      // Thick gnarled bramble roots/vines
    Color cWoodMid   = (Color){ 88, 58, 38, 255 };      // Woody vine highlights
    Color cWallFront = (Color){ 24, 54, 36, 255 };      // Shaded vertical front face (2.5D depth)
    Color cLeafDeep  = (Color){ 32, 74, 46, 255 };      // Interior foliage shadow
    Color cLeafMid   = (Color){ 48, 108, 60, 255 };     // Main hedge foliage green
    Color cLeafHi    = (Color){ 82, 152, 76, 255 };     // Top-left sunlit canopy clusters
    Color cLeafSpec  = (Color){ 126, 188, 96, 255 };    // Crisp upper rim highlights
    Color cThorn     = (Color){ 195, 180, 150, 255 };   // Pale woody thorns

    // 1. Ground Contact Shadow (anchored at y=55.0f to match bush, raccoon & _H wall)
    DrawEllipse((int)(x + 32.0f * s), (int)(y + 55.0f * s), 21.0f * s, 5.5f * s, cGroundShd);

    // 2. Vertical Front Wall Core (gives the 1x1 pillar SNES 2.5D height)
    DrawRectangleRounded((Rectangle){ x + 13.0f * s, y + 24.0f * s, 38.0f * s, 32.0f * s }, 0.35f, 6, cWallFront);

    // 3. Woody Base Roots & Wrapping Bramble Vine
    DrawRectangleRec((Rectangle){ x + 21.0f * s, y + 49.0f * s, 4.5f * s, 7.5f * s }, cWoodDark);
    DrawRectangleRec((Rectangle){ x + 30.0f * s, y + 50.0f * s, 5.0f * s, 7.5f * s }, cWoodDark);
    DrawRectangleRec((Rectangle){ x + 39.0f * s, y + 49.0f * s, 4.5f * s, 7.0f * s }, cWoodDark);

    // Diagonal bramble vine wrapping around the front wall face
    DrawLineEx((Vector2){ x + 14.5f * s, y + 44.5f * s }, (Vector2){ x + 31.0f * s, y + 50.5f * s }, 2.8f * s, cWoodDark);
    DrawLineEx((Vector2){ x + 31.0f * s, y + 50.5f * s }, (Vector2){ x + 49.5f * s, y + 43.5f * s }, 2.8f * s, cWoodMid);

    // 4. Shaded Front & Right Foliage Overhang (2.5D vertical plane)
    DrawCircleV((Vector2){ x + 19.5f * s, y + 40.5f * s }, 9.5f * s, cWallFront);
    DrawCircleV((Vector2){ x + 32.0f * s, y + 42.0f * s }, 10.5f * s, cWallFront);
    DrawCircleV((Vector2){ x + 44.5f * s, y + 40.5f * s }, 9.5f * s, cWallFront);

    DrawCircleV((Vector2){ x + 20.5f * s, y + 35.5f * s }, 9.5f * s, cLeafDeep);
    DrawCircleV((Vector2){ x + 32.0f * s, y + 36.5f * s }, 10.5f * s, cLeafDeep);
    DrawCircleV((Vector2){ x + 43.5f * s, y + 35.5f * s }, 9.5f * s, cLeafDeep);

    // 5. Top Canopy Crown (brighter sunlit top plane, y = 10..32)
    DrawCircleV((Vector2){ x + 20.0f * s, y + 22.0f * s }, 10.5f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 44.0f * s, y + 22.5f * s }, 10.5f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 32.0f * s, y + 18.0f * s }, 12.5f * s, cLeafMid); // Main top dome
    // Front lip of the top canopy
    DrawCircleV((Vector2){ x + 23.0f * s, y + 28.0f * s }, 8.5f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 41.0f * s, y + 28.0f * s }, 8.5f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 32.0f * s, y + 29.0f * s }, 9.0f * s, cLeafMid);

    // 6. Sunlit Top-Left Canopy Highlights
    DrawCircleV((Vector2){ x + 20.0f * s, y + 20.5f * s }, 7.0f * s, cLeafHi);
    DrawCircleV((Vector2){ x + 30.5f * s, y + 16.0f * s }, 8.5f * s, cLeafHi);
    DrawCircleV((Vector2){ x + 28.5f * s, y + 25.5f * s }, 6.0f * s, cLeafHi);

    // Specular rim arcs on top-left curves
    DrawCircleSector((Vector2){ x + 20.0f * s, y + 20.5f * s }, 6.2f * s, 185.0f, 265.0f, 8, cLeafSpec);
    DrawCircleSector((Vector2){ x + 30.5f * s, y + 16.0f * s }, 7.5f * s, 195.0f, 280.0f, 10, cLeafSpec);

    // 7. Sharp Woody Thorns (crown + flanks)
    DrawTriangle(
        (Vector2){ x + 31.5f * s, y + 4.5f * s },
        (Vector2){ x + 29.8f * s, y + 9.5f * s },
        (Vector2){ x + 33.5f * s, y + 9.5f * s },
        cThorn
    );
    DrawTriangle(
        (Vector2){ x + 9.5f * s, y + 26.0f * s },
        (Vector2){ x + 14.0f * s, y + 24.5f * s },
        (Vector2){ x + 14.0f * s, y + 28.0f * s },
        cThorn
    );
    DrawTriangle(
        (Vector2){ x + 54.5f * s, y + 27.0f * s },
        (Vector2){ x + 50.0f * s, y + 25.5f * s },
        (Vector2){ x + 50.0f * s, y + 29.0f * s },
        cThorn
    );
    DrawTriangle(
        (Vector2){ x + 25.0f * s, y + 43.0f * s },
        (Vector2){ x + 23.5f * s, y + 47.0f * s },
        (Vector2){ x + 27.0f * s, y + 47.0f * s },
        cThorn
    );
}

void textures_DrawHedgeWall_X(int col, const ProgramPalette *pal) {
    (void)pal; // Unused in standalone color mode, matching signature
    float x = (float)col, y = 0.0f;
    float s = (float)TILESIZE / 64.0f; // Original "drawing" size is 64px

    // Palette definitions (identical to _H, _V, and _P)
    Color cGroundShd = (Color){ 20, 28, 24, 130 };      // Ambient ground shadow
    Color cWoodDark  = (Color){ 58, 38, 26, 255 };      // Thick gnarled bramble roots/vines
    Color cWoodMid   = (Color){ 88, 58, 38, 255 };      // Woody vine highlights
    Color cWallFront = (Color){ 24, 54, 36, 255 };      // Shaded vertical front/side face (2.5D depth)
    Color cLeafDeep  = (Color){ 32, 74, 46, 255 };      // Interior foliage shadow
    Color cLeafMid   = (Color){ 48, 108, 60, 255 };     // Main hedge foliage green
    Color cLeafHi    = (Color){ 82, 152, 76, 255 };     // Top-left sunlit canopy clusters
    Color cLeafSpec  = (Color){ 126, 188, 96, 255 };    // Crisp upper rim highlights
    Color cThorn     = (Color){ 195, 180, 150, 255 };   // Pale woody thorns

    // 1. Ground Contact Shadow (matches _H horizontal bar + _V vertical column)
    DrawRectangleRec((Rectangle){ x, y + 54.0f * s, 64.0f * s, 7.0f * s }, cGroundShd);
    DrawRectangleRec((Rectangle){ x + 10.0f * s, y, 44.0f * s, 64.0f * s }, cGroundShd);

    // 2. Vertical & Horizontal Wall Cores (strictly inside 0..64px)
    DrawRectangleRec((Rectangle){ x + 13.0f * s, y, 38.0f * s, 64.0f * s }, cWallFront);
    DrawRectangleRec((Rectangle){ x, y + 26.0f * s, 64.0f * s, 26.0f * s }, cWallFront);
    DrawRectangleRounded((Rectangle){ x, y + 40.0f * s, 64.0f * s, 17.0f * s }, 0.35f, 6, cWallFront);

    // 3. Woody Bramble Vines & Roots (aligned with _H and _V entry/exit points)
    // Roots flanking the South stem
    DrawRectangleRec((Rectangle){ x + 6.0f * s, y + 50.0f * s, 5.0f * s, 7.0f * s }, cWoodDark);
    DrawRectangleRec((Rectangle){ x + 51.0f * s, y + 50.0f * s, 5.0f * s, 7.0f * s }, cWoodDark);

    // Vertical vines on North & South arms (matching _V at x=16 and x=48)
    DrawLineEx((Vector2){ x + 16.0f * s, y + 0.0f * s },  (Vector2){ x + 14.0f * s, y + 22.0f * s }, 2.8f * s, cWoodDark);
    DrawLineEx((Vector2){ x + 48.0f * s, y + 0.0f * s },  (Vector2){ x + 50.0f * s, y + 22.0f * s }, 2.8f * s, cWoodDark);
    DrawLineEx((Vector2){ x + 16.0f * s, y + 52.0f * s }, (Vector2){ x + 16.0f * s, y + 64.0f * s }, 2.8f * s, cWoodDark);
    DrawLineEx((Vector2){ x + 48.0f * s, y + 52.0f * s }, (Vector2){ x + 48.0f * s, y + 64.0f * s }, 2.8f * s, cWoodDark);

    // Horizontal vines on West & East front walls (matching _H at y=47.5)
    DrawLineEx((Vector2){ x + 0.0f * s, y + 47.5f * s },  (Vector2){ x + 15.0f * s, y + 51.0f * s }, 3.0f * s, cWoodDark);
    DrawLineEx((Vector2){ x + 49.0f * s, y + 45.0f * s }, (Vector2){ x + 64.0f * s, y + 47.5f * s }, 3.0f * s, cWoodMid);

    // 4. Shaded Front & Right Foliage Underbelly (clipped inside 0..64px)
    // East & West front wall overhangs (matching _H)
    DrawCircleSector((Vector2){ x + 0.0f * s, y + 41.0f * s },  11.0f * s, 270.0f, 450.0f, 10, cWallFront);
    DrawCircleSector((Vector2){ x + 64.0f * s, y + 41.0f * s }, 11.0f * s, 90.0f, 270.0f, 10, cWallFront);
    DrawCircleV((Vector2){ x + 14.0f * s, y + 42.5f * s }, 10.5f * s, cWallFront);
    DrawCircleV((Vector2){ x + 50.0f * s, y + 42.0f * s }, 10.5f * s, cWallFront);

    // North & South right-flank shadows (matching _V)
    DrawCircleSector((Vector2){ x + 43.0f * s, y + 0.0f * s },  10.5f * s, 0.0f, 180.0f, 10, cWallFront);
    DrawCircleSector((Vector2){ x + 43.0f * s, y + 64.0f * s }, 10.5f * s, 180.0f, 360.0f, 10, cWallFront);
    DrawCircleV((Vector2){ x + 43.5f * s, y + 16.0f * s }, 10.0f * s, cWallFront);

    // Deep foliage shadow layer
    DrawCircleSector((Vector2){ x + 0.0f * s, y + 36.0f * s },  10.5f * s, 270.0f, 450.0f, 10, cLeafDeep);
    DrawCircleSector((Vector2){ x + 64.0f * s, y + 36.0f * s }, 10.5f * s, 90.0f, 270.0f, 10, cLeafDeep);
    DrawCircleSector((Vector2){ x + 40.0f * s, y + 0.0f * s },  10.0f * s, 0.0f, 180.0f, 10, cLeafDeep);
    DrawCircleSector((Vector2){ x + 40.0f * s, y + 64.0f * s }, 10.0f * s, 180.0f, 360.0f, 10, cLeafDeep);
    DrawCircleV((Vector2){ x + 15.0f * s, y + 37.0f * s }, 10.5f * s, cLeafDeep);
    DrawCircleV((Vector2){ x + 49.0f * s, y + 36.5f * s }, 10.5f * s, cLeafDeep);
    DrawCircleV((Vector2){ x + 40.5f * s, y + 15.0f * s }, 10.0f * s, cLeafDeep);

    // 5. Main Canopy Plane (all 4 edge seams match _H and _V exactly)
    // West & East half-circles (matching _H at y=22)
    DrawCircleSector((Vector2){ x + 0.0f * s, y + 22.0f * s },  12.0f * s, 270.0f, 450.0f, 12, cLeafMid);
    DrawCircleSector((Vector2){ x + 64.0f * s, y + 22.0f * s }, 12.0f * s, 90.0f, 270.0f, 12, cLeafMid);

    // North & South half-circles (matching _V at x=23 and x=36)
    DrawCircleSector((Vector2){ x + 23.0f * s, y + 0.0f * s },  11.0f * s, 0.0f, 180.0f, 12, cLeafMid);
    DrawCircleSector((Vector2){ x + 36.0f * s, y + 0.0f * s },  10.5f * s, 0.0f, 180.0f, 12, cLeafMid);
    DrawCircleSector((Vector2){ x + 23.0f * s, y + 64.0f * s }, 11.0f * s, 180.0f, 360.0f, 12, cLeafMid);
    DrawCircleSector((Vector2){ x + 36.0f * s, y + 64.0f * s }, 10.5f * s, 180.0f, 360.0f, 12, cLeafMid);

    // Interior hub canopy mounds (connecting all 4 arms smoothly)
    DrawCircleV((Vector2){ x + 16.0f * s, y + 21.0f * s }, 11.5f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 48.0f * s, y + 21.0f * s }, 11.5f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 23.0f * s, y + 15.0f * s }, 11.5f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 36.0f * s, y + 16.0f * s }, 11.0f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 31.0f * s, y + 27.0f * s }, 13.0f * s, cLeafMid); // Central intersection crown
    DrawCircleV((Vector2){ x + 23.0f * s, y + 48.0f * s }, 11.5f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 35.5f * s, y + 49.0f * s }, 11.0f * s, cLeafMid);

    // Front lip on West & East horizontal arms (matching _H)
    DrawCircleV((Vector2){ x + 12.0f * s, y + 27.5f * s }, 9.5f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 51.0f * s, y + 27.5f * s }, 9.5f * s, cLeafMid);

    // 6. Sunlit Top-Left Canopy Highlights (matching _V North/South seam highlights)
    DrawCircleSector((Vector2){ x + 21.5f * s, y + 0.0f * s },  7.5f * s, 0.0f, 180.0f, 10, cLeafHi);
    DrawCircleSector((Vector2){ x + 21.5f * s, y + 64.0f * s }, 7.5f * s, 180.0f, 360.0f, 10, cLeafHi);

    DrawCircleV((Vector2){ x + 14.0f * s, y + 19.0f * s }, 8.0f * s, cLeafHi);
    DrawCircleV((Vector2){ x + 22.0f * s, y + 13.5f * s }, 7.5f * s, cLeafHi);
    DrawCircleV((Vector2){ x + 30.0f * s, y + 24.5f * s }, 9.5f * s, cLeafHi);
    DrawCircleV((Vector2){ x + 47.5f * s, y + 19.0f * s }, 7.5f * s, cLeafHi);
    DrawCircleV((Vector2){ x + 21.5f * s, y + 47.0f * s }, 8.0f * s, cLeafHi);

    // Crisp specular rim arcs on the sunlit central dome & arms
    DrawCircleSector((Vector2){ x + 14.0f * s, y + 19.0f * s }, 7.0f * s, 190.0f, 270.0f, 8, cLeafSpec);
    DrawCircleSector((Vector2){ x + 30.0f * s, y + 24.5f * s }, 8.5f * s, 195.0f, 280.0f, 10, cLeafSpec);
    DrawCircleSector((Vector2){ x + 21.5f * s, y + 47.0f * s }, 7.0f * s, 165.0f, 250.0f, 8, cLeafSpec);

    // 7. Sharp Woody Thorns (tucked into inner crotch corners & flanks so they don't collide with seams)
    DrawTriangle(
        (Vector2){ x + 8.5f * s, y + 11.0f * s },
        (Vector2){ x + 13.0f * s, y + 11.0f * s },
        (Vector2){ x + 11.0f * s, y + 15.0f * s },
        cThorn
    );
    DrawTriangle(
        (Vector2){ x + 55.0f * s, y + 11.5f * s },
        (Vector2){ x + 50.5f * s, y + 11.5f * s },
        (Vector2){ x + 52.5f * s, y + 15.5f * s },
        cThorn
    );
    DrawTriangle(
        (Vector2){ x + 9.0f * s, y + 51.5f * s },
        (Vector2){ x + 13.5f * s, y + 49.0f * s },
        (Vector2){ x + 13.5f * s, y + 53.0f * s },
        cThorn
    );
    DrawTriangle(
        (Vector2){ x + 55.0f * s, y + 51.0f * s },
        (Vector2){ x + 50.5f * s, y + 48.5f * s },
        (Vector2){ x + 50.5f * s, y + 52.5f * s },
        cThorn
    );
}

void textures_DrawHedgeWall_EC_U(int col, const ProgramPalette *pal) {
    (void)pal; // Unused in standalone color mode, matching signature
    float x = (float)col, y = 0.0f;
    float s = (float)TILESIZE / 64.0f; // Original "drawing" size is 64px

    // Palette definitions (identical to _H, _V, _P, and _X)
    Color cGroundShd = (Color){ 20, 28, 24, 130 };      // Ambient ground shadow
    Color cWoodDark  = (Color){ 58, 38, 26, 255 };      // Thick gnarled bramble roots/vines
    Color cWoodMid   = (Color){ 88, 58, 38, 255 };      // Woody vine highlights
    Color cWallFront = (Color){ 24, 54, 36, 255 };      // Shaded vertical side depth
    Color cLeafDeep  = (Color){ 32, 74, 46, 255 };      // Interior foliage shadow
    Color cLeafMid   = (Color){ 48, 108, 60, 255 };     // Main hedge foliage green
    Color cLeafHi    = (Color){ 82, 152, 76, 255 };     // Top-left sunlit canopy clusters
    Color cLeafSpec  = (Color){ 126, 188, 96, 255 };    // Crisp upper rim highlights
    Color cThorn     = (Color){ 195, 180, 150, 255 };   // Pale woody thorns

    // 1. Ground Contact Shadow (rounded at top, flush with _V at y=64.0f)
    DrawCircleSector((Vector2){ x + 32.0f * s, y + 24.0f * s }, 22.0f * s, 180.0f, 360.0f, 14, cGroundShd);
    DrawRectangleRec((Rectangle){ x + 10.0f * s, y + 24.0f * s, 44.0f * s, 40.0f * s }, cGroundShd);

    // 2. Vertical Side-Wall Core (rounded top dome, flush with _V at y=64.0f)
    DrawCircleSector((Vector2){ x + 32.0f * s, y + 24.0f * s }, 19.0f * s, 180.0f, 360.0f, 14, cWallFront);
    DrawRectangleRec((Rectangle){ x + 13.0f * s, y + 24.0f * s, 38.0f * s, 40.0f * s }, cWallFront);

    // 3. Woody Bramble Vines (matching _V at x=16 and x=48 on the bottom seam)
    DrawLineEx((Vector2){ x + 18.0f * s, y + 28.0f * s }, (Vector2){ x + 15.0f * s, y + 46.0f * s }, 2.8f * s, cWoodMid);
    DrawLineEx((Vector2){ x + 15.0f * s, y + 46.0f * s }, (Vector2){ x + 16.0f * s, y + 64.0f * s }, 2.8f * s, cWoodDark);

    DrawLineEx((Vector2){ x + 46.0f * s, y + 26.0f * s }, (Vector2){ x + 49.5f * s, y + 46.0f * s }, 3.0f * s, cWoodDark);
    DrawLineEx((Vector2){ x + 49.5f * s, y + 46.0f * s }, (Vector2){ x + 48.0f * s, y + 64.0f * s }, 3.0f * s, cWoodDark);

    // 4. Shaded Right & Lower Foliage Underbelly (clipped inside 0..64px, matching _V at y=64)
    DrawCircleSector((Vector2){ x + 43.0f * s, y + 64.0f * s }, 10.5f * s, 180.0f, 360.0f, 10, cWallFront);
    DrawCircleV((Vector2){ x + 43.0f * s, y + 51.0f * s }, 10.0f * s, cWallFront);
    DrawCircleV((Vector2){ x + 43.0f * s, y + 36.0f * s }, 10.0f * s, cWallFront);

    DrawCircleSector((Vector2){ x + 40.0f * s, y + 64.0f * s }, 10.0f * s, 180.0f, 360.0f, 10, cLeafDeep);
    DrawCircleV((Vector2){ x + 40.5f * s, y + 49.0f * s }, 10.0f * s, cLeafDeep);
    DrawCircleV((Vector2){ x + 40.5f * s, y + 34.0f * s }, 9.5f * s, cLeafDeep);

    // 5. Main Foliage Column & Rounded Top Cap (seam-bridging half-circles at y=64 match _V)
    DrawCircleSector((Vector2){ x + 23.0f * s, y + 64.0f * s }, 11.0f * s, 180.0f, 360.0f, 12, cLeafMid);
    DrawCircleSector((Vector2){ x + 36.0f * s, y + 64.0f * s }, 10.5f * s, 180.0f, 360.0f, 12, cLeafMid);

    // Lower & mid spine clusters
    DrawCircleV((Vector2){ x + 22.5f * s, y + 49.0f * s }, 11.5f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 35.0f * s, y + 51.0f * s }, 11.0f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 22.0f * s, y + 34.0f * s }, 11.5f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 35.5f * s, y + 36.0f * s }, 11.0f * s, cLeafMid);

    // Rounded North end-cap dome
    DrawCircleV((Vector2){ x + 23.0f * s, y + 21.0f * s }, 10.5f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 36.0f * s, y + 22.0f * s }, 10.0f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 30.0f * s, y + 17.5f * s }, 11.5f * s, cLeafMid);

    // 6. Sunlit Top-Left Canopy Highlights (matching _V at y=64)
    DrawCircleSector((Vector2){ x + 21.5f * s, y + 64.0f * s }, 7.5f * s, 180.0f, 360.0f, 10, cLeafHi);
    DrawCircleV((Vector2){ x + 21.0f * s, y + 49.0f * s }, 8.0f * s, cLeafHi);
    DrawCircleV((Vector2){ x + 21.5f * s, y + 33.5f * s }, 8.0f * s, cLeafHi);
    DrawCircleV((Vector2){ x + 22.0f * s, y + 20.0f * s }, 7.5f * s, cLeafHi);
    DrawCircleV((Vector2){ x + 29.5f * s, y + 16.0f * s }, 8.5f * s, cLeafHi);
    DrawCircleV((Vector2){ x + 31.5f * s, y + 42.0f * s }, 6.5f * s, cLeafHi);

    // Crisp specular rim arcs on the sunlit top dome & left edge
    DrawCircleSector((Vector2){ x + 29.5f * s, y + 16.0f * s }, 7.5f * s, 195.0f, 280.0f, 10, cLeafSpec);
    DrawCircleSector((Vector2){ x + 21.5f * s, y + 33.5f * s }, 7.2f * s, 165.0f, 250.0f, 8, cLeafSpec);
    DrawCircleSector((Vector2){ x + 21.0f * s, y + 49.0f * s }, 7.2f * s, 165.0f, 250.0f, 8, cLeafSpec);

    // 7. Sharp Woody Thorns (crown tip + flanks)
    DrawTriangle(
        (Vector2){ x + 29.5f * s, y + 3.5f * s },
        (Vector2){ x + 27.8f * s, y + 8.5f * s },
        (Vector2){ x + 31.5f * s, y + 8.5f * s },
        cThorn
    );
    DrawTriangle(
        (Vector2){ x + 9.0f * s, y + 44.0f * s },
        (Vector2){ x + 13.5f * s, y + 42.5f * s },
        (Vector2){ x + 13.5f * s, y + 46.0f * s },
        cThorn
    );
    DrawTriangle(
        (Vector2){ x + 55.0f * s, y + 38.0f * s },
        (Vector2){ x + 50.5f * s, y + 36.5f * s },
        (Vector2){ x + 50.5f * s, y + 40.0f * s },
        cThorn
    );
}

void textures_DrawHedgeWall_EC_S(int col, const ProgramPalette *pal) {
    (void)pal; // Unused in standalone color mode, matching signature
    float x = (float)col, y = 0.0f;
    float s = (float)TILESIZE / 64.0f; // Original "drawing" size is 64px

    // Palette definitions (identical to _H, _V, _P, _X, and _EC_U)
    Color cGroundShd = (Color){ 20, 28, 24, 130 };      // Heavy base contact shadow
    Color cWoodDark  = (Color){ 58, 38, 26, 255 };      // Thick gnarled bramble roots/vines
    Color cWoodMid   = (Color){ 88, 58, 38, 255 };      // Woody vine highlights
    Color cWallFront = (Color){ 24, 54, 36, 255 };      // Shaded vertical front face (2.5D depth)
    Color cLeafDeep  = (Color){ 32, 74, 46, 255 };      // Interior foliage shadow
    Color cLeafMid   = (Color){ 48, 108, 60, 255 };     // Main hedge foliage green
    Color cLeafHi    = (Color){ 82, 152, 76, 255 };     // Top sunlit canopy clusters
    Color cLeafSpec  = (Color){ 126, 188, 96, 255 };    // Crisp upper rim highlights
    Color cThorn     = (Color){ 195, 180, 150, 255 };   // Pale woody thorns

    // 1. Heavy Ground Shadow Bar (flush with _H at x=0, rounded cap on right)
    DrawRectangleRec((Rectangle){ x, y + 54.0f * s, 42.0f * s, 7.0f * s }, cGroundShd);
    DrawEllipse((int)(x + 41.0f * s), (int)(y + 57.5f * s), 13.0f * s, 3.5f * s, cGroundShd);

    // 2. Vertical Front Face Base (flush with _H at x=0, rounded 2.5D cap ending around x=54)
    DrawRectangleRec((Rectangle){ x, y + 26.0f * s, 38.0f * s, 26.0f * s }, cWallFront);
    DrawRectangleRounded((Rectangle){ x, y + 40.0f * s, 44.0f * s, 17.0f * s }, 0.35f, 6, cWallFront);
    DrawRectangleRounded((Rectangle){ x + 24.0f * s, y + 25.0f * s, 30.0f * s, 32.0f * s }, 0.45f, 8, cWallFront);

    // 3. Gnarled Woody Brambles & Roots at the Bottom Edge
    DrawRectangleRec((Rectangle){ x + 6.0f * s, y + 50.0f * s, 5.0f * s, 7.0f * s }, cWoodDark);
    DrawRectangleRec((Rectangle){ x + 28.0f * s, y + 49.0f * s, 5.5f * s, 8.0f * s }, cWoodDark);
    DrawRectangleRec((Rectangle){ x + 42.0f * s, y + 48.0f * s, 4.5f * s, 7.0f * s }, cWoodDark);

    // Diagonal bramble vine (starts at x=0, y=47.5f to match _H seamlessly, curls up at right cap)
    DrawLineEx((Vector2){ x + 0.0f * s, y + 47.5f * s },  (Vector2){ x + 22.0f * s, y + 52.0f * s }, 3.0f * s, cWoodDark);
    DrawLineEx((Vector2){ x + 22.0f * s, y + 52.0f * s }, (Vector2){ x + 43.0f * s, y + 45.0f * s }, 3.0f * s, cWoodMid);
    DrawLineEx((Vector2){ x + 43.0f * s, y + 45.0f * s }, (Vector2){ x + 51.0f * s, y + 38.0f * s }, 2.6f * s, cWoodDark);

    // 4. Shaded Front Foliage Overhang (flush with _H at x=0, rounded right end-cap)
    DrawCircleSector((Vector2){ x + 0.0f * s, y + 41.0f * s }, 11.0f * s, 270.0f, 450.0f, 10, cWallFront);
    DrawCircleV((Vector2){ x + 16.0f * s, y + 42.5f * s }, 11.5f * s, cWallFront);
    DrawCircleV((Vector2){ x + 32.0f * s, y + 42.5f * s }, 11.0f * s, cWallFront);
    DrawCircleV((Vector2){ x + 44.0f * s, y + 39.5f * s }, 9.5f * s, cWallFront);

    DrawCircleSector((Vector2){ x + 0.0f * s, y + 36.0f * s }, 10.5f * s, 270.0f, 450.0f, 10, cLeafDeep);
    DrawCircleV((Vector2){ x + 15.0f * s, y + 37.0f * s }, 10.5f * s, cLeafDeep);
    DrawCircleV((Vector2){ x + 31.0f * s, y + 37.0f * s }, 10.5f * s, cLeafDeep);
    DrawCircleV((Vector2){ x + 43.5f * s, y + 34.5f * s }, 9.5f * s, cLeafDeep);

    // 5. Top Canopy Plane (Half-circle at x=0 matches _H at y=22, rounded dome on right)
    DrawCircleSector((Vector2){ x + 0.0f * s, y + 22.0f * s }, 12.0f * s, 270.0f, 450.0f, 12, cLeafMid);

    // Upper canopy mounds
    DrawCircleV((Vector2){ x + 15.0f * s, y + 20.0f * s }, 12.5f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 31.5f * s, y + 18.5f * s }, 13.0f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 43.0f * s, y + 23.0f * s }, 10.5f * s, cLeafMid); // Rounded East cap crown

    // Front lip of the top canopy
    DrawCircleV((Vector2){ x + 12.0f * s, y + 27.5f * s }, 9.5f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 28.0f * s, y + 28.0f * s }, 9.5f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 41.0f * s, y + 28.5f * s }, 8.5f * s, cLeafMid);

    // 6. Sunlit Top-Left Canopy Highlights
    DrawCircleV((Vector2){ x + 13.5f * s, y + 17.5f * s }, 8.5f * s, cLeafHi);
    DrawCircleV((Vector2){ x + 30.0f * s, y + 16.0f * s }, 9.0f * s, cLeafHi);
    DrawCircleV((Vector2){ x + 41.5f * s, y + 21.0f * s }, 6.5f * s, cLeafHi);
    DrawCircleV((Vector2){ x + 26.5f * s, y + 25.0f * s }, 6.0f * s, cLeafHi);

    // Specular rim arcs on top crowns
    DrawCircleSector((Vector2){ x + 13.5f * s, y + 17.5f * s }, 7.5f * s, 195.0f, 275.0f, 8, cLeafSpec);
    DrawCircleSector((Vector2){ x + 30.0f * s, y + 16.0f * s }, 8.0f * s, 195.0f, 280.0f, 10, cLeafSpec);
    DrawCircleSector((Vector2){ x + 41.5f * s, y + 21.0f * s }, 5.8f * s, 195.0f, 265.0f, 8, cLeafSpec);

    // 7. Sharp Woody Thorns (top crown, front bramble, and right tip)
    DrawTriangle(
        (Vector2){ x + 21.0f * s, y + 5.5f * s },
        (Vector2){ x + 19.5f * s, y + 10.5f * s },
        (Vector2){ x + 23.0f * s, y + 10.5f * s },
        cThorn
    );
    DrawTriangle(
        (Vector2){ x + 57.5f * s, y + 25.5f * s },
        (Vector2){ x + 53.0f * s, y + 24.0f * s },
        (Vector2){ x + 53.0f * s, y + 27.5f * s },
        cThorn
    );
    DrawTriangle(
        (Vector2){ x + 14.0f * s, y + 45.0f * s },
        (Vector2){ x + 12.0f * s, y + 49.0f * s },
        (Vector2){ x + 15.5f * s, y + 49.5f * s },
        cThorn
    );
    DrawTriangle(
        (Vector2){ x + 35.0f * s, y + 43.0f * s },
        (Vector2){ x + 33.5f * s, y + 47.0f * s },
        (Vector2){ x + 37.0f * s, y + 47.0f * s },
        cThorn
    );
}

void textures_DrawHedgeWall_T_U(int col, const ProgramPalette *pal) {
    (void)pal; // Unused in standalone color mode, matching signature
    float x = (float)col, y = 0.0f;
    float s = (float)TILESIZE / 64.0f; // Original "drawing" size is 64px

    // Palette definitions (identical to _H, _V, _P, _X, and _EC_*)
    Color cGroundShd = (Color){ 20, 28, 24, 130 };      // Ambient ground shadow
    Color cWoodDark  = (Color){ 58, 38, 26, 255 };      // Thick gnarled bramble roots/vines
    Color cWoodMid   = (Color){ 88, 58, 38, 255 };      // Woody vine highlights
    Color cWallFront = (Color){ 24, 54, 36, 255 };      // Shaded vertical front/side face (2.5D depth)
    Color cLeafDeep  = (Color){ 32, 74, 46, 255 };      // Interior foliage shadow
    Color cLeafMid   = (Color){ 48, 108, 60, 255 };     // Main hedge foliage green
    Color cLeafHi    = (Color){ 82, 152, 76, 255 };     // Top-left sunlit canopy clusters
    Color cLeafSpec  = (Color){ 126, 188, 96, 255 };    // Crisp upper rim highlights
    Color cThorn     = (Color){ 195, 180, 150, 255 };   // Pale woody thorns

    // 1. Ground Contact Shadow (horizontal bar matching _H + upper stem matching _V)
    DrawRectangleRec((Rectangle){ x, y + 54.0f * s, 64.0f * s, 7.0f * s }, cGroundShd);
    DrawRectangleRec((Rectangle){ x + 10.0f * s, y, 44.0f * s, 30.0f * s }, cGroundShd);

    // 2. Wall Cores (North vertical stem + continuous East-West front wall face)
    DrawRectangleRec((Rectangle){ x + 13.0f * s, y, 38.0f * s, 32.0f * s }, cWallFront);
    DrawRectangleRec((Rectangle){ x, y + 26.0f * s, 64.0f * s, 26.0f * s }, cWallFront);
    DrawRectangleRounded((Rectangle){ x, y + 40.0f * s, 64.0f * s, 17.0f * s }, 0.35f, 6, cWallFront);

    // 3. Woody Bramble Vines & Roots
    // North stem flank vines (matching _V at x=16 and x=48 on y=0 seam)
    DrawLineEx((Vector2){ x + 16.0f * s, y + 0.0f * s }, (Vector2){ x + 14.0f * s, y + 22.0f * s }, 2.8f * s, cWoodDark);
    DrawLineEx((Vector2){ x + 48.0f * s, y + 0.0f * s }, (Vector2){ x + 50.0f * s, y + 22.0f * s }, 2.8f * s, cWoodDark);

    // Bottom roots & continuous front diagonal vine (matching _H at x=0 and x=64)
    DrawRectangleRec((Rectangle){ x + 6.0f * s, y + 50.0f * s, 5.0f * s, 7.0f * s }, cWoodDark);
    DrawRectangleRec((Rectangle){ x + 29.0f * s, y + 49.0f * s, 6.0f * s, 8.0f * s }, cWoodDark);
    DrawRectangleRec((Rectangle){ x + 51.0f * s, y + 50.0f * s, 5.0f * s, 7.0f * s }, cWoodDark);

    DrawLineEx((Vector2){ x + 0.0f * s, y + 47.5f * s },  (Vector2){ x + 22.0f * s, y + 52.0f * s }, 3.0f * s, cWoodDark);
    DrawLineEx((Vector2){ x + 22.0f * s, y + 52.0f * s }, (Vector2){ x + 46.0f * s, y + 44.0f * s }, 3.0f * s, cWoodMid);
    DrawLineEx((Vector2){ x + 46.0f * s, y + 44.0f * s }, (Vector2){ x + 64.0f * s, y + 47.5f * s }, 3.0f * s, cWoodDark);

    // 4. Shaded Front & Right Foliage Underbelly (clipped inside 0..64px)
    // North stem right-flank shadow (matching _V at y=0)
    DrawCircleSector((Vector2){ x + 43.0f * s, y + 0.0f * s }, 10.5f * s, 0.0f, 180.0f, 10, cWallFront);
    DrawCircleV((Vector2){ x + 43.5f * s, y + 16.0f * s }, 10.0f * s, cWallFront);

    // Continuous front wall overhang (matching _H)
    DrawCircleSector((Vector2){ x + 0.0f * s, y + 41.0f * s },  11.0f * s, 270.0f, 450.0f, 10, cWallFront);
    DrawCircleSector((Vector2){ x + 64.0f * s, y + 41.0f * s }, 11.0f * s, 90.0f, 270.0f, 10, cWallFront);
    DrawCircleV((Vector2){ x + 16.0f * s, y + 42.5f * s }, 11.5f * s, cWallFront);
    DrawCircleV((Vector2){ x + 33.0f * s, y + 43.0f * s }, 11.5f * s, cWallFront);
    DrawCircleV((Vector2){ x + 49.0f * s, y + 42.0f * s }, 11.5f * s, cWallFront);

    // Deep foliage shadow layer
    DrawCircleSector((Vector2){ x + 40.0f * s, y + 0.0f * s },  10.0f * s, 0.0f, 180.0f, 10, cLeafDeep);
    DrawCircleV((Vector2){ x + 40.5f * s, y + 15.0f * s }, 10.0f * s, cLeafDeep);

    DrawCircleSector((Vector2){ x + 0.0f * s, y + 36.0f * s },  10.5f * s, 270.0f, 450.0f, 10, cLeafDeep);
    DrawCircleSector((Vector2){ x + 64.0f * s, y + 36.0f * s }, 10.5f * s, 90.0f, 270.0f, 10, cLeafDeep);
    DrawCircleV((Vector2){ x + 15.0f * s, y + 37.0f * s }, 10.5f * s, cLeafDeep);
    DrawCircleV((Vector2){ x + 32.0f * s, y + 37.5f * s }, 11.0f * s, cLeafDeep);
    DrawCircleV((Vector2){ x + 49.0f * s, y + 36.5f * s }, 10.5f * s, cLeafDeep);

    // 5. Main Canopy Plane (West, East, and North seams match _H and _V exactly)
    // West & East half-circles (matching _H at y=22)
    DrawCircleSector((Vector2){ x + 0.0f * s, y + 22.0f * s },  12.0f * s, 270.0f, 450.0f, 12, cLeafMid);
    DrawCircleSector((Vector2){ x + 64.0f * s, y + 22.0f * s }, 12.0f * s, 90.0f, 270.0f, 12, cLeafMid);

    // North half-circles (matching _V at x=23 and x=36)
    DrawCircleSector((Vector2){ x + 23.0f * s, y + 0.0f * s }, 11.0f * s, 0.0f, 180.0f, 12, cLeafMid);
    DrawCircleSector((Vector2){ x + 36.0f * s, y + 0.0f * s }, 10.5f * s, 0.0f, 180.0f, 12, cLeafMid);

    // Interior canopy mounds bridging the T-junction
    DrawCircleV((Vector2){ x + 23.0f * s, y + 15.0f * s }, 11.5f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 36.0f * s, y + 16.0f * s }, 11.0f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 15.0f * s, y + 20.5f * s }, 12.0f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 49.5f * s, y + 20.5f * s }, 12.0f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 31.5f * s, y + 23.0f * s }, 13.0f * s, cLeafMid);

    // Front lip of the top canopy (matching _H)
    DrawCircleV((Vector2){ x + 12.0f * s, y + 27.5f * s }, 9.5f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 31.0f * s, y + 28.5f * s }, 10.0f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 51.0f * s, y + 27.5f * s }, 9.5f * s, cLeafMid);

    // 6. Sunlit Top-Left Canopy Highlights
    DrawCircleSector((Vector2){ x + 21.5f * s, y + 0.0f * s }, 7.5f * s, 0.0f, 180.0f, 10, cLeafHi);

    DrawCircleV((Vector2){ x + 21.5f * s, y + 13.5f * s }, 7.5f * s, cLeafHi);
    DrawCircleV((Vector2){ x + 13.5f * s, y + 18.0f * s }, 8.0f * s, cLeafHi);
    DrawCircleV((Vector2){ x + 30.5f * s, y + 20.5f * s }, 9.0f * s, cLeafHi);
    DrawCircleV((Vector2){ x + 48.0f * s, y + 18.5f * s }, 7.5f * s, cLeafHi);
    DrawCircleV((Vector2){ x + 28.0f * s, y + 25.5f * s }, 6.5f * s, cLeafHi);

    // Crisp specular rim arcs on sunlit curves
    DrawCircleSector((Vector2){ x + 13.5f * s, y + 18.0f * s }, 7.0f * s, 195.0f, 275.0f, 8, cLeafSpec);
    DrawCircleSector((Vector2){ x + 30.5f * s, y + 20.5f * s }, 8.0f * s, 195.0f, 280.0f, 10, cLeafSpec);

    // 7. Sharp Woody Thorns (inner crotch corners & front bramble)
    DrawTriangle(
        (Vector2){ x + 8.5f * s, y + 11.0f * s },
        (Vector2){ x + 13.0f * s, y + 11.0f * s },
        (Vector2){ x + 11.0f * s, y + 15.0f * s },
        cThorn
    );
    DrawTriangle(
        (Vector2){ x + 55.0f * s, y + 11.5f * s },
        (Vector2){ x + 50.5f * s, y + 11.5f * s },
        (Vector2){ x + 52.5f * s, y + 15.5f * s },
        cThorn
    );
    DrawTriangle(
        (Vector2){ x + 14.0f * s, y + 45.0f * s },
        (Vector2){ x + 12.0f * s, y + 49.0f * s },
        (Vector2){ x + 15.5f * s, y + 49.5f * s },
        cThorn
    );
    DrawTriangle(
        (Vector2){ x + 36.0f * s, y + 42.5f * s },
        (Vector2){ x + 34.5f * s, y + 46.5f * s },
        (Vector2){ x + 38.0f * s, y + 46.5f * s },
        cThorn
    );
    DrawTriangle(
        (Vector2){ x + 54.0f * s, y + 43.0f * s },
        (Vector2){ x + 52.5f * s, y + 47.0f * s },
        (Vector2){ x + 56.0f * s, y + 47.0f * s },
        cThorn
    );
}

void textures_DrawHedgeWall_T_S(int col, const ProgramPalette *pal) {
    (void)pal; // Unused in standalone color mode, matching signature
    float x = (float)col, y = 0.0f;
    float s = (float)TILESIZE / 64.0f; // Original "drawing" size is 64px

    // Palette definitions (identical to _H, _V, _P, _X, _EC_*, and _T_U)
    Color cGroundShd = (Color){ 20, 28, 24, 130 };      // Ambient ground shadow
    Color cWoodDark  = (Color){ 58, 38, 26, 255 };      // Thick gnarled bramble roots/vines
    Color cWoodMid   = (Color){ 88, 58, 38, 255 };      // Woody vine highlights
    Color cWallFront = (Color){ 24, 54, 36, 255 };      // Shaded vertical front/side face (2.5D depth)
    Color cLeafDeep  = (Color){ 32, 74, 46, 255 };      // Interior foliage shadow
    Color cLeafMid   = (Color){ 48, 108, 60, 255 };     // Main hedge foliage green
    Color cLeafHi    = (Color){ 82, 152, 76, 255 };     // Top-left sunlit canopy clusters
    Color cLeafSpec  = (Color){ 126, 188, 96, 255 };    // Crisp upper rim highlights
    Color cThorn     = (Color){ 195, 180, 150, 255 };   // Pale woody thorns

    // 1. Ground Contact Shadow (vertical spine matching _V + left branch matching _H)
    DrawRectangleRec((Rectangle){ x + 10.0f * s, y, 44.0f * s, 64.0f * s }, cGroundShd);
    DrawRectangleRec((Rectangle){ x, y + 54.0f * s, 32.0f * s, 7.0f * s }, cGroundShd);

    // 2. Wall Cores (North-South spine + West horizontal front face)
    DrawRectangleRec((Rectangle){ x + 13.0f * s, y, 38.0f * s, 64.0f * s }, cWallFront);
    DrawRectangleRec((Rectangle){ x, y + 26.0f * s, 32.0f * s, 26.0f * s }, cWallFront);
    DrawRectangleRounded((Rectangle){ x, y + 40.0f * s, 32.0f * s, 17.0f * s }, 0.35f, 6, cWallFront);

    // 3. Woody Bramble Vines & Roots
    // Vertical spine flank vines (matching _V at x=16 and x=48)
    DrawLineEx((Vector2){ x + 16.0f * s, y + 0.0f * s },  (Vector2){ x + 13.5f * s, y + 24.0f * s }, 2.8f * s, cWoodDark);
    DrawLineEx((Vector2){ x + 13.5f * s, y + 24.0f * s }, (Vector2){ x + 18.0f * s, y + 48.0f * s }, 2.8f * s, cWoodMid);
    DrawLineEx((Vector2){ x + 18.0f * s, y + 48.0f * s }, (Vector2){ x + 16.0f * s, y + 64.0f * s }, 2.8f * s, cWoodDark);

    DrawLineEx((Vector2){ x + 48.0f * s, y + 0.0f * s },  (Vector2){ x + 50.5f * s, y + 32.0f * s }, 3.0f * s, cWoodDark);
    DrawLineEx((Vector2){ x + 50.5f * s, y + 32.0f * s }, (Vector2){ x + 48.0f * s, y + 64.0f * s }, 3.0f * s, cWoodDark);

    // Left arm root & vine (matching _H at x=0, y=47.5)
    DrawRectangleRec((Rectangle){ x + 6.0f * s, y + 50.0f * s, 5.0f * s, 7.0f * s }, cWoodDark);
    DrawLineEx((Vector2){ x + 0.0f * s, y + 47.5f * s }, (Vector2){ x + 22.0f * s, y + 52.0f * s }, 3.0f * s, cWoodDark);

    // 4. Shaded Front & Right Foliage Underbelly (clipped inside 0..64px)
    // West front overhang (matching _H at x=0)
    DrawCircleSector((Vector2){ x + 0.0f * s, y + 41.0f * s }, 11.0f * s, 270.0f, 450.0f, 10, cWallFront);
    DrawCircleV((Vector2){ x + 16.0f * s, y + 42.5f * s }, 11.0f * s, cWallFront);

    // Vertical spine right-flank shadows (matching _V at y=0 and y=64)
    DrawCircleSector((Vector2){ x + 43.0f * s, y + 0.0f * s },  10.5f * s, 0.0f, 180.0f, 10, cWallFront);
    DrawCircleSector((Vector2){ x + 43.0f * s, y + 64.0f * s }, 10.5f * s, 180.0f, 360.0f, 10, cWallFront);
    DrawCircleV((Vector2){ x + 43.5f * s, y + 18.0f * s }, 10.5f * s, cWallFront);
    DrawCircleV((Vector2){ x + 43.5f * s, y + 36.0f * s }, 10.5f * s, cWallFront);
    DrawCircleV((Vector2){ x + 43.0f * s, y + 51.0f * s }, 10.0f * s, cWallFront);

    // Deep foliage shadow layer
    DrawCircleSector((Vector2){ x + 0.0f * s, y + 36.0f * s },  10.5f * s, 270.0f, 450.0f, 10, cLeafDeep);
    DrawCircleSector((Vector2){ x + 40.0f * s, y + 0.0f * s },  10.0f * s, 0.0f, 180.0f, 10, cLeafDeep);
    DrawCircleSector((Vector2){ x + 40.0f * s, y + 64.0f * s }, 10.0f * s, 180.0f, 360.0f, 10, cLeafDeep);
    DrawCircleV((Vector2){ x + 15.0f * s, y + 37.0f * s }, 10.5f * s, cLeafDeep);
    DrawCircleV((Vector2){ x + 40.5f * s, y + 16.0f * s }, 10.0f * s, cLeafDeep);
    DrawCircleV((Vector2){ x + 41.0f * s, y + 33.0f * s }, 10.5f * s, cLeafDeep);
    DrawCircleV((Vector2){ x + 40.5f * s, y + 49.0f * s }, 10.0f * s, cLeafDeep);

    // 5. Main Canopy Plane (West, North, and South seams match _H and _V exactly)
    DrawCircleSector((Vector2){ x + 0.0f * s, y + 22.0f * s },  12.0f * s, 270.0f, 450.0f, 12, cLeafMid);
    DrawCircleSector((Vector2){ x + 23.0f * s, y + 0.0f * s },  11.0f * s, 0.0f, 180.0f, 12, cLeafMid);
    DrawCircleSector((Vector2){ x + 36.0f * s, y + 0.0f * s },  10.5f * s, 0.0f, 180.0f, 12, cLeafMid);
    DrawCircleSector((Vector2){ x + 23.0f * s, y + 64.0f * s }, 11.0f * s, 180.0f, 360.0f, 12, cLeafMid);
    DrawCircleSector((Vector2){ x + 36.0f * s, y + 64.0f * s }, 10.5f * s, 180.0f, 360.0f, 12, cLeafMid);

    // Interior canopy mounds connecting West arm into North-South spine
    DrawCircleV((Vector2){ x + 15.0f * s, y + 20.5f * s }, 12.0f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 23.0f * s, y + 16.0f * s }, 11.5f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 35.0f * s, y + 18.0f * s }, 11.0f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 25.0f * s, y + 32.0f * s }, 12.5f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 35.5f * s, y + 36.0f * s }, 11.0f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 22.5f * s, y + 49.0f * s }, 11.5f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 35.0f * s, y + 51.0f * s }, 11.0f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 12.0f * s, y + 27.5f * s }, 9.5f * s, cLeafMid);

    // 6. Sunlit Top-Left Canopy Highlights
    DrawCircleSector((Vector2){ x + 21.5f * s, y + 0.0f * s },  7.5f * s, 0.0f, 180.0f, 10, cLeafHi);
    DrawCircleSector((Vector2){ x + 21.5f * s, y + 64.0f * s }, 7.5f * s, 180.0f, 360.0f, 10, cLeafHi);

    DrawCircleV((Vector2){ x + 14.0f * s, y + 18.5f * s }, 8.0f * s, cLeafHi);
    DrawCircleV((Vector2){ x + 21.5f * s, y + 15.0f * s }, 8.0f * s, cLeafHi);
    DrawCircleV((Vector2){ x + 23.0f * s, y + 31.0f * s }, 8.5f * s, cLeafHi);
    DrawCircleV((Vector2){ x + 21.0f * s, y + 49.0f * s }, 8.0f * s, cLeafHi);
    DrawCircleV((Vector2){ x + 31.5f * s, y + 24.0f * s }, 6.5f * s, cLeafHi);
    DrawCircleV((Vector2){ x + 31.0f * s, y + 42.0f * s }, 6.5f * s, cLeafHi);

    // Crisp specular rim arcs on the sunlit left edge & hub
    DrawCircleSector((Vector2){ x + 14.0f * s, y + 18.5f * s }, 7.0f * s, 190.0f, 270.0f, 8, cLeafSpec);
    DrawCircleSector((Vector2){ x + 23.0f * s, y + 31.0f * s }, 7.5f * s, 165.0f, 255.0f, 8, cLeafSpec);
    DrawCircleSector((Vector2){ x + 21.0f * s, y + 49.0f * s }, 7.2f * s, 165.0f, 250.0f, 8, cLeafSpec);

    // 7. Sharp Woody Thorns (left crotch, right flanks, and bottom-left arm)
    DrawTriangle(
        (Vector2){ x + 8.5f * s, y + 11.0f * s },
        (Vector2){ x + 13.0f * s, y + 11.0f * s },
        (Vector2){ x + 11.0f * s, y + 15.0f * s },
        cThorn
    );
    DrawTriangle(
        (Vector2){ x + 55.5f * s, y + 14.0f * s },
        (Vector2){ x + 51.0f * s, y + 12.5f * s },
        (Vector2){ x + 51.0f * s, y + 16.0f * s },
        cThorn
    );
    DrawTriangle(
        (Vector2){ x + 55.0f * s, y + 38.0f * s },
        (Vector2){ x + 50.5f * s, y + 36.5f * s },
        (Vector2){ x + 50.5f * s, y + 40.0f * s },
        cThorn
    );
    DrawTriangle(
        (Vector2){ x + 14.0f * s, y + 45.0f * s },
        (Vector2){ x + 12.0f * s, y + 49.0f * s },
        (Vector2){ x + 15.5f * s, y + 49.5f * s },
        cThorn
    );
}

void textures_DrawHedgeWall_C_TL(int col, const ProgramPalette *pal) {
    (void)pal; // Unused in standalone color mode, matching signature
    float x = (float)col, y = 0.0f;
    float s = (float)TILESIZE / 64.0f; // Original "drawing" size is 64px

    // Palette definitions (identical to all previous hedge pieces)
    Color cGroundShd = (Color){ 20, 28, 24, 130 };      // Ambient ground shadow
    Color cWoodDark  = (Color){ 58, 38, 26, 255 };      // Thick gnarled bramble roots/vines
    Color cWoodMid   = (Color){ 88, 58, 38, 255 };      // Woody vine highlights
    Color cWallFront = (Color){ 24, 54, 36, 255 };      // Shaded vertical front/side face (2.5D depth)
    Color cLeafDeep  = (Color){ 32, 74, 46, 255 };      // Interior foliage shadow
    Color cLeafMid   = (Color){ 48, 108, 60, 255 };     // Main hedge foliage green
    Color cLeafHi    = (Color){ 82, 152, 76, 255 };     // Top-left sunlit canopy clusters
    Color cLeafSpec  = (Color){ 126, 188, 96, 255 };    // Crisp upper rim highlights
    Color cThorn     = (Color){ 195, 180, 150, 255 };   // Pale woody thorns

    // 1. Ground Contact Shadow (South stem matching _V + East arm matching _H)
    DrawRectangleRec((Rectangle){ x + 10.0f * s, y + 24.0f * s, 44.0f * s, 40.0f * s }, cGroundShd);
    DrawRectangleRec((Rectangle){ x + 22.0f * s, y + 54.0f * s, 42.0f * s, 7.0f * s }, cGroundShd);
    DrawCircleSector((Vector2){ x + 24.0f * s, y + 28.0f * s }, 14.0f * s, 180.0f, 270.0f, 10, cGroundShd);

    // 2. Wall Cores (rounded top-left corner joining East & South arms)
    DrawRectangleRec((Rectangle){ x + 13.0f * s, y + 24.0f * s, 38.0f * s, 40.0f * s }, cWallFront);
    DrawRectangleRec((Rectangle){ x + 26.0f * s, y + 26.0f * s, 38.0f * s, 26.0f * s }, cWallFront);
    DrawRectangleRounded((Rectangle){ x + 20.0f * s, y + 40.0f * s, 44.0f * s, 17.0f * s }, 0.35f, 6, cWallFront);
    DrawCircleSector((Vector2){ x + 27.0f * s, y + 28.0f * s }, 14.0f * s, 180.0f, 270.0f, 10, cWallFront);

    // 3. Woody Bramble Vines & Roots
    // South stem left flank vine (matching _V at x=16, y=64)
    DrawLineEx((Vector2){ x + 18.0f * s, y + 32.0f * s }, (Vector2){ x + 15.0f * s, y + 48.0f * s }, 2.8f * s, cWoodMid);
    DrawLineEx((Vector2){ x + 15.0f * s, y + 48.0f * s }, (Vector2){ x + 16.0f * s, y + 64.0f * s }, 2.8f * s, cWoodDark);

    // Inner crotch vine (matching _V at x=48, y=64)
    DrawLineEx((Vector2){ x + 49.0f * s, y + 52.0f * s }, (Vector2){ x + 48.0f * s, y + 64.0f * s }, 2.8f * s, cWoodDark);

    // East front wall root & diagonal vine (matching _H at x=64, y=47.5)
    DrawRectangleRec((Rectangle){ x + 51.0f * s, y + 50.0f * s, 5.0f * s, 7.0f * s }, cWoodDark);
    DrawLineEx((Vector2){ x + 46.0f * s, y + 44.5f * s }, (Vector2){ x + 64.0f * s, y + 47.5f * s }, 3.0f * s, cWoodDark);

    // 4. Shaded Front & Right Foliage Underbelly (clipped inside 0..64px)
    // South stem right-flank shadow (matching _V at y=64)
    DrawCircleSector((Vector2){ x + 43.0f * s, y + 64.0f * s }, 10.5f * s, 180.0f, 360.0f, 10, cWallFront);
    DrawCircleV((Vector2){ x + 43.5f * s, y + 51.0f * s }, 10.0f * s, cWallFront);

    // East front wall overhang (matching _H at x=64)
    DrawCircleSector((Vector2){ x + 64.0f * s, y + 41.0f * s }, 11.0f * s, 90.0f, 270.0f, 10, cWallFront);
    DrawCircleV((Vector2){ x + 50.0f * s, y + 42.0f * s }, 11.0f * s, cWallFront);

    // Deep foliage shadow layer
    DrawCircleSector((Vector2){ x + 40.0f * s, y + 64.0f * s }, 10.0f * s, 180.0f, 360.0f, 10, cLeafDeep);
    DrawCircleSector((Vector2){ x + 64.0f * s, y + 36.0f * s }, 10.5f * s, 90.0f, 270.0f, 10, cLeafDeep);
    DrawCircleV((Vector2){ x + 40.5f * s, y + 49.0f * s }, 10.0f * s, cLeafDeep);
    DrawCircleV((Vector2){ x + 49.5f * s, y + 36.5f * s }, 10.5f * s, cLeafDeep);

    // 5. Main Canopy Plane (East seam matches _H at y=22; South seam matches _V at x=23 & x=36)
    DrawCircleSector((Vector2){ x + 64.0f * s, y + 22.0f * s }, 12.0f * s, 90.0f, 270.0f, 12, cLeafMid);
    DrawCircleSector((Vector2){ x + 23.0f * s, y + 64.0f * s }, 11.0f * s, 180.0f, 360.0f, 12, cLeafMid);
    DrawCircleSector((Vector2){ x + 36.0f * s, y + 64.0f * s }, 10.5f * s, 180.0f, 360.0f, 12, cLeafMid);

    // Corner dome & connecting arm mounds
    DrawCircleV((Vector2){ x + 24.0f * s, y + 23.0f * s }, 12.5f * s, cLeafMid); // Main TL corner crown
    DrawCircleV((Vector2){ x + 37.0f * s, y + 20.0f * s }, 12.0f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 50.0f * s, y + 20.5f * s }, 12.5f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 22.5f * s, y + 36.0f * s }, 11.5f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 35.5f * s, y + 36.0f * s }, 11.0f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 22.5f * s, y + 49.0f * s }, 11.5f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 35.0f * s, y + 51.0f * s }, 11.0f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 51.0f * s, y + 27.5f * s }, 9.5f * s, cLeafMid);

    // 6. Sunlit Top-Left Canopy Highlights (strong top-left light on outer corner!)
    DrawCircleSector((Vector2){ x + 21.5f * s, y + 64.0f * s }, 7.5f * s, 180.0f, 360.0f, 10, cLeafHi);
    DrawCircleV((Vector2){ x + 22.5f * s, y + 21.0f * s }, 9.0f * s, cLeafHi);
    DrawCircleV((Vector2){ x + 35.5f * s, y + 18.0f * s }, 8.0f * s, cLeafHi);
    DrawCircleV((Vector2){ x + 48.5f * s, y + 18.5f * s }, 7.5f * s, cLeafHi);
    DrawCircleV((Vector2){ x + 21.5f * s, y + 35.0f * s }, 8.0f * s, cLeafHi);
    DrawCircleV((Vector2){ x + 21.0f * s, y + 49.0f * s }, 8.0f * s, cLeafHi);

    // Crisp specular rim arcs on the sunlit top-left corner & edge
    DrawCircleSector((Vector2){ x + 22.5f * s, y + 21.0f * s }, 8.0f * s, 185.0f, 275.0f, 10, cLeafSpec);
    DrawCircleSector((Vector2){ x + 35.5f * s, y + 18.0f * s }, 7.0f * s, 195.0f, 275.0f, 8, cLeafSpec);
    DrawCircleSector((Vector2){ x + 21.5f * s, y + 35.0f * s }, 7.2f * s, 165.0f, 250.0f, 8, cLeafSpec);
    DrawCircleSector((Vector2){ x + 21.0f * s, y + 49.0f * s }, 7.2f * s, 165.0f, 250.0f, 8, cLeafSpec);

    // 7. Sharp Woody Thorns
    DrawTriangle(
        (Vector2){ x + 13.0f * s, y + 12.0f * s },
        (Vector2){ x + 15.0f * s, y + 17.0f * s },
        (Vector2){ x + 18.0f * s, y + 14.0f * s },
        cThorn
    );
    DrawTriangle(
        (Vector2){ x + 9.0f * s, y + 44.0f * s },
        (Vector2){ x + 13.5f * s, y + 42.5f * s },
        (Vector2){ x + 13.5f * s, y + 46.0f * s },
        cThorn
    );
    DrawTriangle(
        (Vector2){ x + 54.0f * s, y + 43.0f * s },
        (Vector2){ x + 52.5f * s, y + 47.0f * s },
        (Vector2){ x + 56.0f * s, y + 47.0f * s },
        cThorn
    );
}

void textures_DrawHedgeWall_C_TR(int col, const ProgramPalette *pal) {
    (void)pal; // Unused in standalone color mode, matching signature
    float x = (float)col, y = 0.0f;
    float s = (float)TILESIZE / 64.0f; // Original "drawing" size is 64px

    // Palette definitions (identical to all previous hedge pieces)
    Color cGroundShd = (Color){ 20, 28, 24, 130 };      // Ambient ground shadow
    Color cWoodDark  = (Color){ 58, 38, 26, 255 };      // Thick gnarled bramble roots/vines
    Color cWoodMid   = (Color){ 88, 58, 38, 255 };      // Woody vine highlights
    Color cWallFront = (Color){ 24, 54, 36, 255 };      // Shaded vertical front/side face (2.5D depth)
    Color cLeafDeep  = (Color){ 32, 74, 46, 255 };      // Interior foliage shadow
    Color cLeafMid   = (Color){ 48, 108, 60, 255 };     // Main hedge foliage green
    Color cLeafHi    = (Color){ 82, 152, 76, 255 };     // Top-left sunlit canopy clusters
    Color cLeafSpec  = (Color){ 126, 188, 96, 255 };    // Crisp upper rim highlights
    Color cThorn     = (Color){ 195, 180, 150, 255 };   // Pale woody thorns

    // 1. Ground Contact Shadow (West arm matching _H + South stem matching _V)
    DrawRectangleRec((Rectangle){ x, y + 54.0f * s, 42.0f * s, 7.0f * s }, cGroundShd);
    DrawRectangleRec((Rectangle){ x + 10.0f * s, y + 24.0f * s, 44.0f * s, 40.0f * s }, cGroundShd);
    DrawCircleSector((Vector2){ x + 40.0f * s, y + 28.0f * s }, 14.0f * s, 270.0f, 360.0f, 10, cGroundShd);

    // 2. Wall Cores (rounded top-right corner joining West & South arms)
    DrawRectangleRec((Rectangle){ x, y + 26.0f * s, 38.0f * s, 26.0f * s }, cWallFront);
    DrawRectangleRounded((Rectangle){ x, y + 40.0f * s, 44.0f * s, 17.0f * s }, 0.35f, 6, cWallFront);
    DrawRectangleRec((Rectangle){ x + 13.0f * s, y + 24.0f * s, 38.0f * s, 40.0f * s }, cWallFront);
    DrawCircleSector((Vector2){ x + 37.0f * s, y + 28.0f * s }, 14.0f * s, 270.0f, 360.0f, 10, cWallFront);

    // 3. Woody Bramble Vines & Roots
    // West front wall root & diagonal vine (matching _H at x=0, y=47.5)
    DrawRectangleRec((Rectangle){ x + 6.0f * s, y + 50.0f * s, 5.0f * s, 7.0f * s }, cWoodDark);
    DrawLineEx((Vector2){ x + 0.0f * s, y + 47.5f * s }, (Vector2){ x + 22.0f * s, y + 52.0f * s }, 3.0f * s, cWoodDark);

    // South stem flank vines (matching _V at x=16 and x=48, y=64)
    DrawLineEx((Vector2){ x + 15.0f * s, y + 52.0f * s }, (Vector2){ x + 16.0f * s, y + 64.0f * s }, 2.8f * s, cWoodDark);
    DrawLineEx((Vector2){ x + 49.5f * s, y + 48.0f * s }, (Vector2){ x + 48.0f * s, y + 64.0f * s }, 3.0f * s, cWoodDark);

    // 4. Shaded Front & Right Foliage Underbelly (clipped inside 0..64px)
    // West front overhang (matching _H at x=0)
    DrawCircleSector((Vector2){ x + 0.0f * s, y + 41.0f * s }, 11.0f * s, 270.0f, 450.0f, 10, cWallFront);
    DrawCircleV((Vector2){ x + 16.0f * s, y + 42.5f * s }, 11.0f * s, cWallFront);

    // South stem right-flank shadow (matching _V at y=64)
    DrawCircleSector((Vector2){ x + 43.0f * s, y + 64.0f * s }, 10.5f * s, 180.0f, 360.0f, 10, cWallFront);
    DrawCircleV((Vector2){ x + 43.5f * s, y + 51.0f * s }, 10.0f * s, cWallFront);
    DrawCircleV((Vector2){ x + 44.0f * s, y + 34.0f * s }, 10.5f * s, cWallFront);

    // Deep foliage shadow layer
    DrawCircleSector((Vector2){ x + 0.0f * s, y + 36.0f * s },  10.5f * s, 270.0f, 450.0f, 10, cLeafDeep);
    DrawCircleSector((Vector2){ x + 40.0f * s, y + 64.0f * s }, 10.0f * s, 180.0f, 360.0f, 10, cLeafDeep);
    DrawCircleV((Vector2){ x + 15.0f * s, y + 37.0f * s }, 10.5f * s, cLeafDeep);
    DrawCircleV((Vector2){ x + 40.5f * s, y + 49.0f * s }, 10.0f * s, cLeafDeep);
    DrawCircleV((Vector2){ x + 41.0f * s, y + 32.0f * s }, 10.5f * s, cLeafDeep);

    // 5. Main Canopy Plane (West seam matches _H at y=22; South seam matches _V at x=23 & x=36)
    DrawCircleSector((Vector2){ x + 0.0f * s, y + 22.0f * s },  12.0f * s, 270.0f, 450.0f, 12, cLeafMid);
    DrawCircleSector((Vector2){ x + 23.0f * s, y + 64.0f * s }, 11.0f * s, 180.0f, 360.0f, 12, cLeafMid);
    DrawCircleSector((Vector2){ x + 36.0f * s, y + 64.0f * s }, 10.5f * s, 180.0f, 360.0f, 12, cLeafMid);

    // Corner dome & connecting arm mounds
    DrawCircleV((Vector2){ x + 15.0f * s, y + 20.5f * s }, 12.0f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 28.0f * s, y + 20.0f * s }, 12.0f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 40.5f * s, y + 23.0f * s }, 12.5f * s, cLeafMid); // Main TR corner crown
    DrawCircleV((Vector2){ x + 22.5f * s, y + 36.0f * s }, 11.5f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 35.5f * s, y + 36.0f * s }, 11.0f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 22.5f * s, y + 49.0f * s }, 11.5f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 35.0f * s, y + 51.0f * s }, 11.0f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 12.0f * s, y + 27.5f * s }, 9.5f * s, cLeafMid);

    // 6. Sunlit Top-Left Canopy Highlights
    DrawCircleSector((Vector2){ x + 21.5f * s, y + 64.0f * s }, 7.5f * s, 180.0f, 360.0f, 10, cLeafHi);
    DrawCircleV((Vector2){ x + 13.5f * s, y + 18.0f * s }, 8.0f * s, cLeafHi);
    DrawCircleV((Vector2){ x + 27.0f * s, y + 18.0f * s }, 8.0f * s, cLeafHi);
    DrawCircleV((Vector2){ x + 39.0f * s, y + 21.0f * s }, 8.0f * s, cLeafHi);
    DrawCircleV((Vector2){ x + 21.5f * s, y + 35.0f * s }, 8.0f * s, cLeafHi);
    DrawCircleV((Vector2){ x + 21.0f * s, y + 49.0f * s }, 8.0f * s, cLeafHi);

    // Crisp specular rim arcs on the sunlit top-left curves
    DrawCircleSector((Vector2){ x + 13.5f * s, y + 18.0f * s }, 7.0f * s, 195.0f, 275.0f, 8, cLeafSpec);
    DrawCircleSector((Vector2){ x + 27.0f * s, y + 18.0f * s }, 7.0f * s, 195.0f, 275.0f, 8, cLeafSpec);
    DrawCircleSector((Vector2){ x + 39.0f * s, y + 21.0f * s }, 6.8f * s, 195.0f, 270.0f, 8, cLeafSpec);
    DrawCircleSector((Vector2){ x + 21.0f * s, y + 49.0f * s }, 7.2f * s, 165.0f, 250.0f, 8, cLeafSpec);

    // 7. Sharp Woody Thorns
    DrawTriangle(
        (Vector2){ x + 51.0f * s, y + 12.0f * s },
        (Vector2){ x + 46.0f * s, y + 14.0f * s },
        (Vector2){ x + 49.0f * s, y + 17.0f * s },
        cThorn
    );
    DrawTriangle(
        (Vector2){ x + 14.0f * s, y + 45.0f * s },
        (Vector2){ x + 12.0f * s, y + 49.0f * s },
        (Vector2){ x + 15.5f * s, y + 49.5f * s },
        cThorn
    );
    DrawTriangle(
        (Vector2){ x + 55.0f * s, y + 38.0f * s },
        (Vector2){ x + 50.5f * s, y + 36.5f * s },
        (Vector2){ x + 50.5f * s, y + 40.0f * s },
        cThorn
    );
}

void textures_DrawHedgeWall_C_BL(int col, const ProgramPalette *pal) {
    (void)pal; // Unused in standalone color mode, matching signature
    float x = (float)col, y = 0.0f;
    float s = (float)TILESIZE / 64.0f; // Original "drawing" size is 64px

    // Palette definitions (identical to all previous hedge pieces)
    Color cGroundShd = (Color){ 20, 28, 24, 130 };      // Ambient ground shadow
    Color cWoodDark  = (Color){ 58, 38, 26, 255 };      // Thick gnarled bramble roots/vines
    Color cWoodMid   = (Color){ 88, 58, 38, 255 };      // Woody vine highlights
    Color cWallFront = (Color){ 24, 54, 36, 255 };      // Shaded vertical front/side face (2.5D depth)
    Color cLeafDeep  = (Color){ 32, 74, 46, 255 };      // Interior foliage shadow
    Color cLeafMid   = (Color){ 48, 108, 60, 255 };     // Main hedge foliage green
    Color cLeafHi    = (Color){ 82, 152, 76, 255 };     // Top-left sunlit canopy clusters
    Color cLeafSpec  = (Color){ 126, 188, 96, 255 };    // Crisp upper rim highlights
    Color cThorn     = (Color){ 195, 180, 150, 255 };   // Pale woody thorns

    // 1. Ground Contact Shadow (North stem matching _V + East arm matching _H)
    DrawRectangleRec((Rectangle){ x + 10.0f * s, y, 44.0f * s, 45.0f * s }, cGroundShd);
    DrawRectangleRec((Rectangle){ x + 22.0f * s, y + 54.0f * s, 42.0f * s, 7.0f * s }, cGroundShd);
    DrawEllipse((int)(x + 23.0f * s), (int)(y + 57.5f * s), 13.0f * s, 3.5f * s, cGroundShd);

    // 2. Wall Cores (rounded bottom-left corner joining North & East arms)
    DrawRectangleRec((Rectangle){ x + 13.0f * s, y, 38.0f * s, 42.0f * s }, cWallFront);
    DrawRectangleRec((Rectangle){ x + 26.0f * s, y + 26.0f * s, 38.0f * s, 26.0f * s }, cWallFront);
    DrawRectangleRounded((Rectangle){ x + 10.0f * s, y + 25.0f * s, 32.0f * s, 32.0f * s }, 0.45f, 8, cWallFront);
    DrawRectangleRounded((Rectangle){ x + 20.0f * s, y + 40.0f * s, 44.0f * s, 17.0f * s }, 0.35f, 6, cWallFront);

    // 3. Woody Bramble Vines & Roots
    // North stem flank vines (matching _V at x=16 and x=48 on y=0 seam)
    DrawLineEx((Vector2){ x + 16.0f * s, y + 0.0f * s },  (Vector2){ x + 13.5f * s, y + 24.0f * s }, 2.8f * s, cWoodDark);
    DrawLineEx((Vector2){ x + 13.5f * s, y + 24.0f * s }, (Vector2){ x + 17.0f * s, y + 44.0f * s }, 2.8f * s, cWoodMid);
    DrawLineEx((Vector2){ x + 48.0f * s, y + 0.0f * s },  (Vector2){ x + 50.0f * s, y + 22.0f * s }, 2.8f * s, cWoodDark);

    // Bottom roots & front diagonal vine (matching _H at x=64, y=47.5)
    DrawRectangleRec((Rectangle){ x + 20.0f * s, y + 49.0f * s, 5.0f * s, 7.5f * s }, cWoodDark);
    DrawRectangleRec((Rectangle){ x + 36.0f * s, y + 50.0f * s, 5.0f * s, 7.0f * s }, cWoodDark);
    DrawRectangleRec((Rectangle){ x + 51.0f * s, y + 50.0f * s, 5.0f * s, 7.0f * s }, cWoodDark);

    DrawLineEx((Vector2){ x + 16.0f * s, y + 46.0f * s }, (Vector2){ x + 31.0f * s, y + 51.5f * s }, 3.0f * s, cWoodDark);
    DrawLineEx((Vector2){ x + 31.0f * s, y + 51.5f * s }, (Vector2){ x + 46.0f * s, y + 44.0f * s }, 3.0f * s, cWoodMid);
    DrawLineEx((Vector2){ x + 46.0f * s, y + 44.0f * s }, (Vector2){ x + 64.0f * s, y + 47.5f * s }, 3.0f * s, cWoodDark);

    // 4. Shaded Front & Right Foliage Underbelly (clipped inside 0..64px)
    // North stem right-flank shadow (matching _V at y=0)
    DrawCircleSector((Vector2){ x + 43.0f * s, y + 0.0f * s }, 10.5f * s, 0.0f, 180.0f, 10, cWallFront);
    DrawCircleV((Vector2){ x + 43.5f * s, y + 16.0f * s }, 10.0f * s, cWallFront);

    // Rounded bottom-left & East front wall overhang (matching _H at x=64)
    DrawCircleSector((Vector2){ x + 64.0f * s, y + 41.0f * s }, 11.0f * s, 90.0f, 270.0f, 10, cWallFront);
    DrawCircleV((Vector2){ x + 20.0f * s, y + 40.5f * s }, 10.0f * s, cWallFront);
    DrawCircleV((Vector2){ x + 34.0f * s, y + 43.0f * s }, 11.5f * s, cWallFront);
    DrawCircleV((Vector2){ x + 49.0f * s, y + 42.0f * s }, 11.5f * s, cWallFront);

    // Deep foliage shadow layer
    DrawCircleSector((Vector2){ x + 40.0f * s, y + 0.0f * s },  10.0f * s, 0.0f, 180.0f, 10, cLeafDeep);
    DrawCircleSector((Vector2){ x + 64.0f * s, y + 36.0f * s }, 10.5f * s, 90.0f, 270.0f, 10, cLeafDeep);
    DrawCircleV((Vector2){ x + 40.5f * s, y + 15.0f * s }, 10.0f * s, cLeafDeep);
    DrawCircleV((Vector2){ x + 20.5f * s, y + 35.5f * s }, 9.5f * s, cLeafDeep);
    DrawCircleV((Vector2){ x + 33.5f * s, y + 37.5f * s }, 11.0f * s, cLeafDeep);
    DrawCircleV((Vector2){ x + 49.0f * s, y + 36.5f * s }, 10.5f * s, cLeafDeep);

    // 5. Main Canopy Plane (North seam matches _V at x=23 & x=36; East seam matches _H at y=22)
    DrawCircleSector((Vector2){ x + 23.0f * s, y + 0.0f * s },  11.0f * s, 0.0f, 180.0f, 12, cLeafMid);
    DrawCircleSector((Vector2){ x + 36.0f * s, y + 0.0f * s },  10.5f * s, 0.0f, 180.0f, 12, cLeafMid);
    DrawCircleSector((Vector2){ x + 64.0f * s, y + 22.0f * s }, 12.0f * s, 90.0f, 270.0f, 12, cLeafMid);

    // Corner dome & connecting arm mounds
    DrawCircleV((Vector2){ x + 22.0f * s, y + 15.0f * s }, 11.5f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 35.5f * s, y + 16.5f * s }, 11.0f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 23.5f * s, y + 26.5f * s }, 12.0f * s, cLeafMid); // BL outer corner crown
    DrawCircleV((Vector2){ x + 37.5f * s, y + 23.0f * s }, 12.0f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 50.0f * s, y + 20.5f * s }, 12.5f * s, cLeafMid);

    // Front lip of the top canopy
    DrawCircleV((Vector2){ x + 25.0f * s, y + 28.5f * s }, 9.0f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 38.0f * s, y + 28.5f * s }, 9.5f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 51.0f * s, y + 27.5f * s }, 9.5f * s, cLeafMid);

    // 6. Sunlit Top-Left Canopy Highlights
    DrawCircleSector((Vector2){ x + 21.5f * s, y + 0.0f * s }, 7.5f * s, 0.0f, 180.0f, 10, cLeafHi);
    DrawCircleV((Vector2){ x + 21.0f * s, y + 14.5f * s }, 8.0f * s, cLeafHi);
    DrawCircleV((Vector2){ x + 22.0f * s, y + 25.0f * s }, 8.5f * s, cLeafHi);
    DrawCircleV((Vector2){ x + 36.0f * s, y + 21.0f * s }, 8.0f * s, cLeafHi);
    DrawCircleV((Vector2){ x + 48.5f * s, y + 18.5f * s }, 7.5f * s, cLeafHi);

    // Crisp specular rim arcs on the sunlit left edge & corner
    DrawCircleSector((Vector2){ x + 21.0f * s, y + 14.5f * s }, 7.0f * s, 165.0f, 250.0f, 8, cLeafSpec);
    DrawCircleSector((Vector2){ x + 22.0f * s, y + 25.0f * s }, 7.5f * s, 165.0f, 255.0f, 8, cLeafSpec);
    DrawCircleSector((Vector2){ x + 48.5f * s, y + 18.5f * s }, 6.8f * s, 195.0f, 270.0f, 8, cLeafSpec);

    // 7. Sharp Woody Thorns (inner crotch, left flank, and bottom-right front bramble)
    DrawTriangle(
        (Vector2){ x + 55.0f * s, y + 11.5f * s },
        (Vector2){ x + 50.5f * s, y + 11.5f * s },
        (Vector2){ x + 52.5f * s, y + 15.5f * s },
        cThorn
    );
    DrawTriangle(
        (Vector2){ x + 8.5f * s, y + 21.0f * s },
        (Vector2){ x + 13.0f * s, y + 19.5f * s },
        (Vector2){ x + 13.0f * s, y + 23.0f * s },
        cThorn
    );
    DrawTriangle(
        (Vector2){ x + 36.0f * s, y + 42.5f * s },
        (Vector2){ x + 34.5f * s, y + 46.5f * s },
        (Vector2){ x + 38.0f * s, y + 46.5f * s },
        cThorn
    );
    DrawTriangle(
        (Vector2){ x + 54.0f * s, y + 43.0f * s },
        (Vector2){ x + 52.5f * s, y + 47.0f * s },
        (Vector2){ x + 56.0f * s, y + 47.0f * s },
        cThorn
    );
}

void textures_DrawHedgeWall_C_BR(int col, const ProgramPalette *pal) {
    (void)pal; // Unused in standalone color mode, matching signature
    float x = (float)col, y = 0.0f;
    float s = (float)TILESIZE / 64.0f; // Original "drawing" size is 64px

    // Palette definitions (identical to all previous hedge pieces)
    Color cGroundShd = (Color){ 20, 28, 24, 130 };      // Ambient ground shadow
    Color cWoodDark  = (Color){ 58, 38, 26, 255 };      // Thick gnarled bramble roots/vines
    Color cWoodMid   = (Color){ 88, 58, 38, 255 };      // Woody vine highlights
    Color cWallFront = (Color){ 24, 54, 36, 255 };      // Shaded vertical front/side face (2.5D depth)
    Color cLeafDeep  = (Color){ 32, 74, 46, 255 };      // Interior foliage shadow
    Color cLeafMid   = (Color){ 48, 108, 60, 255 };     // Main hedge foliage green
    Color cLeafHi    = (Color){ 82, 152, 76, 255 };     // Top-left sunlit canopy clusters
    Color cLeafSpec  = (Color){ 126, 188, 96, 255 };    // Crisp upper rim highlights
    Color cThorn     = (Color){ 195, 180, 150, 255 };   // Pale woody thorns

    // 1. Ground Contact Shadow (West arm matching _H + North stem matching _V)
    DrawRectangleRec((Rectangle){ x, y + 54.0f * s, 42.0f * s, 7.0f * s }, cGroundShd);
    DrawRectangleRec((Rectangle){ x + 10.0f * s, y, 44.0f * s, 45.0f * s }, cGroundShd);
    DrawEllipse((int)(x + 41.0f * s), (int)(y + 57.5f * s), 13.0f * s, 3.5f * s, cGroundShd);

    // 2. Wall Cores (rounded bottom-right corner joining West & North arms)
    DrawRectangleRec((Rectangle){ x, y + 26.0f * s, 38.0f * s, 26.0f * s }, cWallFront);
    DrawRectangleRounded((Rectangle){ x, y + 40.0f * s, 44.0f * s, 17.0f * s }, 0.35f, 6, cWallFront);
    DrawRectangleRec((Rectangle){ x + 13.0f * s, y, 38.0f * s, 42.0f * s }, cWallFront);
    DrawRectangleRounded((Rectangle){ x + 22.0f * s, y + 25.0f * s, 32.0f * s, 32.0f * s }, 0.45f, 8, cWallFront);

    // 3. Woody Bramble Vines & Roots
    // North stem flank vines (matching _V at x=16 and x=48 on y=0 seam)
    DrawLineEx((Vector2){ x + 16.0f * s, y + 0.0f * s },  (Vector2){ x + 14.0f * s, y + 22.0f * s }, 2.8f * s, cWoodDark);
    DrawLineEx((Vector2){ x + 48.0f * s, y + 0.0f * s },  (Vector2){ x + 50.5f * s, y + 26.0f * s }, 3.0f * s, cWoodDark);
    DrawLineEx((Vector2){ x + 50.5f * s, y + 26.0f * s }, (Vector2){ x + 46.5f * s, y + 45.0f * s }, 2.8f * s, cWoodMid);

    // West front wall root & diagonal vine (matching _H at x=0, y=47.5)
    DrawRectangleRec((Rectangle){ x + 6.0f * s, y + 50.0f * s, 5.0f * s, 7.0f * s }, cWoodDark);
    DrawRectangleRec((Rectangle){ x + 25.0f * s, y + 49.5f * s, 5.0f * s, 7.5f * s }, cWoodDark);
    DrawRectangleRec((Rectangle){ x + 41.0f * s, y + 48.5f * s, 4.5f * s, 7.0f * s }, cWoodDark);

    DrawLineEx((Vector2){ x + 0.0f * s, y + 47.5f * s },  (Vector2){ x + 22.0f * s, y + 52.0f * s }, 3.0f * s, cWoodDark);
    DrawLineEx((Vector2){ x + 22.0f * s, y + 52.0f * s }, (Vector2){ x + 46.5f * s, y + 45.0f * s }, 3.0f * s, cWoodMid);

    // 4. Shaded Front & Right Foliage Underbelly (clipped inside 0..64px)
    // North stem right-flank shadow (matching _V at y=0)
    DrawCircleSector((Vector2){ x + 43.0f * s, y + 0.0f * s }, 10.5f * s, 0.0f, 180.0f, 10, cWallFront);
    DrawCircleV((Vector2){ x + 43.5f * s, y + 18.0f * s }, 10.5f * s, cWallFront);
    DrawCircleV((Vector2){ x + 44.0f * s, y + 36.0f * s }, 10.0f * s, cWallFront);

    // West front wall overhang (matching _H at x=0)
    DrawCircleSector((Vector2){ x + 0.0f * s, y + 41.0f * s }, 11.0f * s, 270.0f, 450.0f, 10, cWallFront);
    DrawCircleV((Vector2){ x + 16.0f * s, y + 42.5f * s }, 11.5f * s, cWallFront);
    DrawCircleV((Vector2){ x + 32.0f * s, y + 42.5f * s }, 11.0f * s, cWallFront);

    // Deep foliage shadow layer
    DrawCircleSector((Vector2){ x + 40.0f * s, y + 0.0f * s },  10.0f * s, 0.0f, 180.0f, 10, cLeafDeep);
    DrawCircleSector((Vector2){ x + 0.0f * s, y + 36.0f * s },  10.5f * s, 270.0f, 450.0f, 10, cLeafDeep);
    DrawCircleV((Vector2){ x + 40.5f * s, y + 16.0f * s }, 10.0f * s, cLeafDeep);
    DrawCircleV((Vector2){ x + 41.0f * s, y + 33.0f * s }, 10.0f * s, cLeafDeep);
    DrawCircleV((Vector2){ x + 15.0f * s, y + 37.0f * s }, 10.5f * s, cLeafDeep);
    DrawCircleV((Vector2){ x + 31.0f * s, y + 37.0f * s }, 10.5f * s, cLeafDeep);

    // 5. Main Canopy Plane (West seam matches _H at y=22; North seam matches _V at x=23 & x=36)
    DrawCircleSector((Vector2){ x + 0.0f * s, y + 22.0f * s },  12.0f * s, 270.0f, 450.0f, 12, cLeafMid);
    DrawCircleSector((Vector2){ x + 23.0f * s, y + 0.0f * s },  11.0f * s, 0.0f, 180.0f, 12, cLeafMid);
    DrawCircleSector((Vector2){ x + 36.0f * s, y + 0.0f * s },  10.5f * s, 0.0f, 180.0f, 12, cLeafMid);

    // Corner dome & connecting arm mounds
    DrawCircleV((Vector2){ x + 15.0f * s, y + 20.5f * s }, 12.0f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 23.0f * s, y + 15.5f * s }, 11.5f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 35.5f * s, y + 17.5f * s }, 11.0f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 38.5f * s, y + 26.0f * s }, 11.5f * s, cLeafMid); // BR outer corner crown
    DrawCircleV((Vector2){ x + 25.0f * s, y + 25.5f * s }, 11.5f * s, cLeafMid);

    // Front lip of the top canopy
    DrawCircleV((Vector2){ x + 12.0f * s, y + 27.5f * s }, 9.5f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 26.5f * s, y + 28.5f * s }, 9.5f * s, cLeafMid);
    DrawCircleV((Vector2){ x + 38.5f * s, y + 29.0f * s }, 8.5f * s, cLeafMid);

    // 6. Sunlit Top-Left Canopy Highlights
    DrawCircleSector((Vector2){ x + 21.5f * s, y + 0.0f * s }, 7.5f * s, 0.0f, 180.0f, 10, cLeafHi);
    DrawCircleV((Vector2){ x + 13.5f * s, y + 18.0f * s }, 8.0f * s, cLeafHi);
    DrawCircleV((Vector2){ x + 21.5f * s, y + 14.5f * s }, 7.5f * s, cLeafHi);
    DrawCircleV((Vector2){ x + 24.5f * s, y + 24.0f * s }, 8.0f * s, cLeafHi);
    DrawCircleV((Vector2){ x + 36.5f * s, y + 24.0f * s }, 6.5f * s, cLeafHi);

    // Crisp specular rim arcs on the sunlit top-left curves
    DrawCircleSector((Vector2){ x + 13.5f * s, y + 18.0f * s }, 7.0f * s, 195.0f, 275.0f, 8, cLeafSpec);
    DrawCircleSector((Vector2){ x + 24.5f * s, y + 24.0f * s }, 7.5f * s, 185.0f, 265.0f, 8, cLeafSpec);

    // 7. Sharp Woody Thorns (inner crotch, right flank, and bottom-left front bramble)
    DrawTriangle(
        (Vector2){ x + 8.5f * s, y + 11.0f * s },
        (Vector2){ x + 13.0f * s, y + 11.0f * s },
        (Vector2){ x + 11.0f * s, y + 15.0f * s },
        cThorn
    );
    DrawTriangle(
        (Vector2){ x + 55.5f * s, y + 14.0f * s },
        (Vector2){ x + 51.0f * s, y + 12.5f * s },
        (Vector2){ x + 51.0f * s, y + 16.0f * s },
        cThorn
    );
    DrawTriangle(
        (Vector2){ x + 14.0f * s, y + 45.0f * s },
        (Vector2){ x + 12.0f * s, y + 49.0f * s },
        (Vector2){ x + 15.5f * s, y + 49.5f * s },
        cThorn
    );
}

void textures_DrawBoulder_01(int col, const ProgramPalette *pal) {
    (void)pal; // Unused in standalone color mode, matching signature
    float x = (float)col, y = 0.0f;
    float s = (float)TILESIZE / 64.0f; // Original "drawing" size is 64px

    // Palette definitions (cool weathered slate matching raccoon greys + warm earth contact)
    Color cGroundShd = (Color){ 20, 28, 24, 130 };      // Ambient ground contact shadow
    Color cRockDeep  = (Color){ 54, 58, 68, 255 };      // Shaded vertical front wall & crevices
    Color cRockMid   = (Color){ 96, 102, 114, 255 };    // Main weathered stone body
    Color cRockHi    = (Color){ 142, 148, 160, 255 };   // Sunlit upper-left stone facets
    Color cRockSpec  = (Color){ 185, 190, 200, 255 };   // Crisp top-left edge bevel
    Color cCrack     = (Color){ 36, 40, 48, 255 };      // Sharp fracture lines

    // 1. Ground Contact Shadow (anchored at y=55.0f to match bush, raccoon & hedges)
    DrawEllipse((int)(x + 32.0f * s), (int)(y + 55.0f * s), 24.0f * s, 5.5f * s, cGroundShd);

    // 2. Main Boulder Silhouette (broad, chunky SNES obstacle silhouette)
    // Shaded vertical front base (2.5D wall thickness)
    DrawCircleV((Vector2){ x + 21.0f * s, y + 41.0f * s }, 13.5f * s, cRockDeep);
    DrawCircleV((Vector2){ x + 43.0f * s, y + 41.5f * s }, 13.0f * s, cRockDeep);
    DrawCircleV((Vector2){ x + 32.0f * s, y + 43.0f * s }, 14.0f * s, cRockDeep);
    DrawRectangleRounded((Rectangle){ x + 10.0f * s, y + 34.0f * s, 44.0f * s, 21.0f * s }, 0.45f, 8, cRockDeep);

    // 3. Sunlit Top Plane (tilted toward viewer for SNES 2.5D perspective)
    DrawCircleV((Vector2){ x + 21.5f * s, y + 31.5f * s }, 12.5f * s, cRockMid);
    DrawCircleV((Vector2){ x + 42.5f * s, y + 32.0f * s }, 12.0f * s, cRockMid);
    DrawCircleV((Vector2){ x + 32.0f * s, y + 25.0f * s }, 14.5f * s, cRockMid);
    DrawEllipse((int)(x + 32.0f * s), (int)(y + 32.0f * s), 20.5f * s, 12.5f * s, cRockMid);

    // 4. Faceted Top-Left Light Planes
    DrawCircleV((Vector2){ x + 28.0f * s, y + 22.0f * s }, 10.5f * s, cRockHi);
    DrawCircleV((Vector2){ x + 19.5f * s, y + 29.0f * s }, 8.5f * s, cRockHi);
    DrawEllipse((int)(x + 29.0f * s), (int)(y + 25.5f * s), 13.0f * s, 7.5f * s, cRockHi);

    // Crisp specular bevels along top-left ridge
    DrawCircleSector((Vector2){ x + 28.0f * s, y + 22.0f * s }, 9.5f * s, 195.0f, 275.0f, 10, cRockSpec);
    DrawCircleSector((Vector2){ x + 19.5f * s, y + 29.0f * s }, 7.5f * s, 185.0f, 255.0f, 8, cRockSpec);

    // 5. Chiseled Stone Fractures & Front Wall Chips
    DrawLineEx((Vector2){ x + 36.0f * s, y + 24.0f * s }, (Vector2){ x + 40.5f * s, y + 32.0f * s }, 1.4f * s, cCrack);
    DrawLineEx((Vector2){ x + 40.5f * s, y + 32.0f * s }, (Vector2){ x + 38.0f * s, y + 38.0f * s }, 1.4f * s, cCrack);

    DrawLineEx((Vector2){ x + 21.0f * s, y + 41.0f * s }, (Vector2){ x + 24.0f * s, y + 48.0f * s }, 1.5f * s, cCrack);
    DrawLineEx((Vector2){ x + 24.0f * s, y + 48.0f * s }, (Vector2){ x + 22.5f * s, y + 53.5f * s }, 1.5f * s, cCrack);

    // Subtle mid-tone catch-light on the front vertical face
    DrawTriangle(
        (Vector2){ x + 28.0f * s, y + 41.0f * s },
        (Vector2){ x + 34.0f * s, y + 42.5f * s },
        (Vector2){ x + 30.0f * s, y + 46.5f * s },
        cRockMid
    );
}

void textures_DrawBoulder_02(int col, const ProgramPalette *pal) {
    (void)pal; // Unused in standalone color mode, matching signature
    float x = (float)col, y = 0.0f;
    float s = (float)TILESIZE / 64.0f; // Original "drawing" size is 64px

    // Palette definitions (stone ramp + bush/hedge moss greens)
    Color cGroundShd = (Color){ 20, 28, 24, 130 };      // Ambient ground contact shadow
    Color cRockDeep  = (Color){ 54, 58, 68, 255 };      // Shaded vertical front wall
    Color cRockMid   = (Color){ 96, 102, 114, 255 };    // Main weathered stone body
    Color cRockHi    = (Color){ 142, 148, 160, 255 };   // Sunlit stone facets
    Color cRockSpec  = (Color){ 185, 190, 200, 255 };   // Crisp stone edge bevel
    Color cMossDeep  = (Color){ 32, 74, 46, 255 };      // Moss overhang shadow lip
    Color cMossMid   = (Color){ 52, 118, 65, 255 };     // Lush moss cap
    Color cMossHi    = (Color){ 88, 162, 82, 255 };     // Sunlit moss highlight
    Color cMossSpec  = (Color){ 135, 198, 102, 255 };   // Crisp moss rim highlight

    // 1. Ground Contact Shadow
    DrawEllipse((int)(x + 32.0f * s), (int)(y + 55.0f * s), 23.5f * s, 5.5f * s, cGroundShd);

    // 2. Shaded Vertical Front Base
    DrawCircleV((Vector2){ x + 20.5f * s, y + 41.5f * s }, 13.0f * s, cRockDeep);
    DrawCircleV((Vector2){ x + 43.5f * s, y + 41.0f * s }, 13.0f * s, cRockDeep);
    DrawRectangleRounded((Rectangle){ x + 10.5f * s, y + 34.0f * s, 43.0f * s, 21.0f * s }, 0.45f, 8, cRockDeep);

    // 3. Main Stone Body & Sunlit Top Plane
    DrawCircleV((Vector2){ x + 21.0f * s, y + 31.0f * s }, 12.0f * s, cRockMid);
    DrawCircleV((Vector2){ x + 43.0f * s, y + 31.5f * s }, 12.0f * s, cRockMid);
    DrawCircleV((Vector2){ x + 32.0f * s, y + 24.5f * s }, 14.0f * s, cRockMid);
    DrawEllipse((int)(x + 32.0f * s), (int)(y + 32.0f * s), 20.0f * s, 12.0f * s, cRockMid);

    // Exposed stone highlights on right & lower-left shoulders
    DrawCircleV((Vector2){ x + 41.0f * s, y + 26.5f * s }, 7.5f * s, cRockHi);
    DrawCircleSector((Vector2){ x + 41.0f * s, y + 26.5f * s }, 6.8f * s, 210.0f, 290.0f, 8, cRockSpec);

    // 4. Thick Velvet Moss Cap Draped Over Top-Left Crown
    // Dark moss under-shadow (gives thickness where moss hangs over stone)
    DrawCircleV((Vector2){ x + 21.0f * s, y + 28.0f * s }, 8.5f * s, cMossDeep);
    DrawCircleV((Vector2){ x + 30.0f * s, y + 27.5f * s }, 9.5f * s, cMossDeep);
    DrawCircleV((Vector2){ x + 16.5f * s, y + 34.5f * s }, 6.0f * s, cMossDeep);

    // Main moss blanket
    DrawCircleV((Vector2){ x + 29.5f * s, y + 21.0f * s }, 10.5f * s, cMossMid);
    DrawCircleV((Vector2){ x + 20.5f * s, y + 25.5f * s }, 8.5f * s, cMossMid);
    DrawCircleV((Vector2){ x + 37.5f * s, y + 22.5f * s }, 7.0f * s, cMossMid);
    DrawCircleV((Vector2){ x + 16.5f * s, y + 32.5f * s }, 5.5f * s, cMossMid);
    // Dangling moss tongue spilling down the front lip
    DrawEllipse((int)(x + 27.0f * s), (int)(y + 32.5f * s), 4.0f * s, 6.5f * s, cMossMid);

    // Sunlit moss highlights & specular rim
    DrawCircleV((Vector2){ x + 28.0f * s, y + 19.5f * s }, 7.5f * s, cMossHi);
    DrawCircleV((Vector2){ x + 19.5f * s, y + 24.5f * s }, 5.5f * s, cMossHi);
    DrawCircleSector((Vector2){ x + 28.0f * s, y + 19.5f * s }, 6.8f * s, 195.0f, 275.0f, 8, cMossSpec);
    DrawCircleSector((Vector2){ x + 19.5f * s, y + 24.5f * s }, 4.8f * s, 185.0f, 260.0f, 6, cMossSpec);

    // 5. Small Base Moss Patch Tucked on Lower-Right Foot
    DrawCircleV((Vector2){ x + 44.5f * s, y + 51.0f * s }, 4.5f * s, cMossDeep);
    DrawCircleV((Vector2){ x + 44.0f * s, y + 49.5f * s }, 3.8f * s, cMossMid);
    DrawCircleV((Vector2){ x + 43.0f * s, y + 48.5f * s }, 2.2f * s, cMossHi);
}

void textures_DrawBoulder_03(int col, const ProgramPalette *pal) {
    (void)pal; // Unused in standalone color mode, matching signature
    float x = (float)col, y = 0.0f;
    float s = (float)TILESIZE / 64.0f; // Original "drawing" size is 64px

    // Palette definitions (weathered stone ramp + bright foreground grass blades)
    Color cGroundShd = (Color){ 20, 28, 24, 130 };      // Ambient ground contact shadow
    Color cRockDeep  = (Color){ 54, 58, 68, 255 };      // Shaded vertical front wall & crevices
    Color cRockMid   = (Color){ 96, 102, 114, 255 };    // Main weathered stone body
    Color cRockHi    = (Color){ 142, 148, 160, 255 };   // Sunlit upper-left stone facets
    Color cRockSpec  = (Color){ 185, 190, 200, 255 };   // Crisp top-left edge bevel
    Color cCrack     = (Color){ 36, 40, 48, 255 };      // Sharp fracture lines
    Color cGrassDeep = (Color){ 32, 74, 46, 255 };      // Grass base shadow
    Color cGrassMid  = (Color){ 52, 118, 65, 255 };     // Mid grass blades
    Color cGrassHi   = (Color){ 96, 172, 86, 255 };     // Sunlit grass tips

    // 1. Ground Contact Shadow (anchored at y=55.0f)
    DrawEllipse((int)(x + 32.0f * s), (int)(y + 55.0f * s), 21.5f * s, 5.5f * s, cGroundShd);

    // 2. Tall Vertical Front Wall Base (2.5D height)
    DrawCircleV((Vector2){ x + 21.0f * s, y + 41.0f * s }, 11.5f * s, cRockDeep);
    DrawCircleV((Vector2){ x + 43.0f * s, y + 42.0f * s }, 11.0f * s, cRockDeep);
    DrawRectangleRounded((Rectangle){ x + 13.0f * s, y + 26.0f * s, 38.0f * s, 29.0f * s }, 0.4f, 8, cRockDeep);

    // 3. Taller Asymmetric Stone Body & Top Crown
    DrawCircleV((Vector2){ x + 23.0f * s, y + 28.0f * s }, 11.5f * s, cRockMid);
    DrawCircleV((Vector2){ x + 41.0f * s, y + 30.0f * s }, 11.0f * s, cRockMid);
    DrawCircleV((Vector2){ x + 31.0f * s, y + 18.5f * s }, 13.0f * s, cRockMid);  // Tall upper peak
    DrawEllipse((int)(x + 32.0f * s), (int)(y + 28.0f * s), 18.0f * s, 13.5f * s, cRockMid);

    // 4. Sunlit Top-Left Facets & Specular Bevels
    DrawCircleV((Vector2){ x + 29.0f * s, y + 16.5f * s }, 9.5f * s, cRockHi);
    DrawCircleV((Vector2){ x + 21.0f * s, y + 26.0f * s }, 8.0f * s, cRockHi);
    DrawCircleSector((Vector2){ x + 29.0f * s, y + 16.5f * s }, 8.5f * s, 195.0f, 275.0f, 10, cRockSpec);
    DrawCircleSector((Vector2){ x + 21.0f * s, y + 26.0f * s }, 7.0f * s, 180.0f, 250.0f, 8, cRockSpec);

    // 5. Deep Vertical Cracks & Chiseled Facet Lines
    DrawLineEx((Vector2){ x + 34.5f * s, y + 12.0f * s }, (Vector2){ x + 31.5f * s, y + 23.0f * s }, 1.6f * s, cCrack);
    DrawLineEx((Vector2){ x + 31.5f * s, y + 23.0f * s }, (Vector2){ x + 34.0f * s, y + 33.0f * s }, 1.6f * s, cCrack);
    DrawLineEx((Vector2){ x + 34.0f * s, y + 33.0f * s }, (Vector2){ x + 32.0f * s, y + 42.0f * s }, 1.4f * s, cCrack);

    // Secondary horizontal shelf fracture on front face
    DrawLineEx((Vector2){ x + 18.0f * s, y + 40.0f * s }, (Vector2){ x + 28.5f * s, y + 38.5f * s }, 1.4f * s, cCrack);

    // 6. Foreground Grass Patches Growing Up in Front of the Base
    // Left grass clump (3 layered blades)
    DrawTriangle(
        (Vector2){ x + 13.5f * s, y + 44.5f * s },
        (Vector2){ x + 15.0f * s, y + 55.5f * s },
        (Vector2){ x + 18.5f * s, y + 55.5f * s },
        cGrassMid
    );
    DrawTriangle(
        (Vector2){ x + 18.0f * s, y + 42.0f * s },
        (Vector2){ x + 16.5f * s, y + 55.5f * s },
        (Vector2){ x + 20.5f * s, y + 55.5f * s },
        cGrassHi
    );
    DrawTriangle(
        (Vector2){ x + 22.5f * s, y + 45.5f * s },
        (Vector2){ x + 19.0f * s, y + 55.5f * s },
        (Vector2){ x + 22.5f * s, y + 55.5f * s },
        cGrassDeep
    );

    // Right grass clump (4 layered blades reaching up the shaded front face)
    DrawTriangle(
        (Vector2){ x + 39.5f * s, y + 45.0f * s },
        (Vector2){ x + 40.0f * s, y + 55.5f * s },
        (Vector2){ x + 43.5f * s, y + 55.5f * s },
        cGrassDeep
    );
    DrawTriangle(
        (Vector2){ x + 44.0f * s, y + 41.5f * s },
        (Vector2){ x + 42.0f * s, y + 55.5f * s },
        (Vector2){ x + 46.0f * s, y + 55.5f * s },
        cGrassHi
    );
    DrawTriangle(
        (Vector2){ x + 48.5f * s, y + 44.0f * s },
        (Vector2){ x + 44.5f * s, y + 55.5f * s },
        (Vector2){ x + 48.0f * s, y + 55.5f * s },
        cGrassMid
    );
    DrawTriangle(
        (Vector2){ x + 51.5f * s, y + 47.5f * s },
        (Vector2){ x + 46.5f * s, y + 55.5f * s },
        (Vector2){ x + 49.5f * s, y + 55.5f * s },
        cGrassHi
    );
}

void textures_DrawBoulder_04(int col, const ProgramPalette *pal) {
    (void)pal; // Unused in standalone color mode, matching signature
    float x = (float)col, y = 0.0f;
    float s = (float)TILESIZE / 64.0f; // Original "drawing" size is 64px

    // Palette definitions
    Color cGroundShd = (Color){ 20, 28, 24, 130 };      // Ambient ground contact shadow
    Color cRockDeep  = (Color){ 54, 58, 68, 255 };      // Shaded vertical front wall & crevices
    Color cRockMid   = (Color){ 96, 102, 114, 255 };    // Main weathered stone body
    Color cRockHi    = (Color){ 142, 148, 160, 255 };   // Sunlit upper-left stone facets
    Color cRockSpec  = (Color){ 185, 190, 200, 255 };   // Crisp top-left edge bevel
    Color cMossDeep  = (Color){ 32, 74, 46, 255 };      // Moss shadow
    Color cMossMid   = (Color){ 52, 118, 65, 255 };     // Lush moss & mid grass
    Color cGrassHi   = (Color){ 96, 172, 86, 255 };     // Sunlit grass & moss highlights

    // 1. Ground Contact Shadow (anchored at y=55.0f)
    DrawEllipse((int)(x + 32.0f * s), (int)(y + 55.0f * s), 25.0f * s, 5.5f * s, cGroundShd);

    // 2. Back-Right Secondary Boulder (drawn first so main boulder overlaps cleanly)
    DrawCircleV((Vector2){ x + 44.5f * s, y + 43.0f * s }, 10.5f * s, cRockDeep);
    DrawCircleV((Vector2){ x + 44.5f * s, y + 36.5f * s }, 10.0f * s, cRockMid);
    DrawCircleV((Vector2){ x + 42.5f * s, y + 34.0f * s }, 6.5f * s, cRockHi);
    DrawCircleSector((Vector2){ x + 42.5f * s, y + 34.0f * s }, 5.8f * s, 195.0f, 275.0f, 8, cRockSpec);

    // 3. Main Front-Left Boulder
    // Shaded vertical front base
    DrawCircleV((Vector2){ x + 19.0f * s, y + 42.0f * s }, 12.0f * s, cRockDeep);
    DrawCircleV((Vector2){ x + 31.0f * s, y + 43.0f * s }, 12.0f * s, cRockDeep);
    DrawRectangleRounded((Rectangle){ x + 9.0f * s, y + 33.0f * s, 32.0f * s, 22.0f * s }, 0.45f, 8, cRockDeep);

    // Sunlit top plane
    DrawCircleV((Vector2){ x + 19.5f * s, y + 32.5f * s }, 11.5f * s, cRockMid);
    DrawCircleV((Vector2){ x + 30.5f * s, y + 33.0f * s }, 11.5f * s, cRockMid);
    DrawCircleV((Vector2){ x + 24.5f * s, y + 25.5f * s }, 13.0f * s, cRockMid);

    // Top-left stone highlight & specular bevel
    DrawCircleV((Vector2){ x + 22.5f * s, y + 23.5f * s }, 9.5f * s, cRockHi);
    DrawCircleV((Vector2){ x + 17.5f * s, y + 30.5f * s }, 7.5f * s, cRockHi);
    DrawCircleSector((Vector2){ x + 22.5f * s, y + 23.5f * s }, 8.5f * s, 195.0f, 275.0f, 10, cRockSpec);

    // 4. Moss Patch Nestled in the Saddle Between Both Rocks
    DrawCircleV((Vector2){ x + 34.5f * s, y + 33.5f * s }, 5.5f * s, cMossDeep);
    DrawCircleV((Vector2){ x + 34.0f * s, y + 31.5f * s }, 5.0f * s, cMossMid);
    DrawCircleV((Vector2){ x + 33.0f * s, y + 30.0f * s }, 3.0f * s, cGrassHi);

    // 5. Little Pebble & Front Grass Tuft Tucked in Front of the Seam
    DrawCircleV((Vector2){ x + 14.0f * s, y + 52.0f * s }, 4.2f * s, cRockDeep);
    DrawCircleV((Vector2){ x + 13.5f * s, y + 50.5f * s }, 3.5f * s, cRockMid);
    DrawCircleV((Vector2){ x + 12.8f * s, y + 49.5f * s }, 1.8f * s, cRockHi);

    // Center-front grass tuft covering the join between the two rocks
    DrawTriangle(
        (Vector2){ x + 31.0f * s, y + 44.5f * s },
        (Vector2){ x + 32.0f * s, y + 55.5f * s },
        (Vector2){ x + 35.5f * s, y + 55.5f * s },
        cMossDeep
    );
    DrawTriangle(
        (Vector2){ x + 35.5f * s, y + 42.0f * s },
        (Vector2){ x + 33.5f * s, y + 55.5f * s },
        (Vector2){ x + 37.5f * s, y + 55.5f * s },
        cGrassHi
    );
    DrawTriangle(
        (Vector2){ x + 39.5f * s, y + 45.0f * s },
        (Vector2){ x + 36.0f * s, y + 55.5f * s },
        (Vector2){ x + 39.5f * s, y + 55.5f * s },
        cMossMid
    );
}

void textures_DrawCherryPie(int col, const ProgramPalette *pal) {
    (void)pal; // Unused in standalone color mode, matching signature
    float x = (float)col, y = 0.0f;
    float s = (float)TILESIZE / 64.0f; // Original "drawing" size is 64px

    // Palette definitions (warm bakery crust, glossy cherry glaze & cool tin pan)
    Color cGroundShd = (Color){ 20, 28, 24, 120 };       // Ambient table/ground shadow
    Color cTinDark   = (Color){ 110, 118, 128, 255 };    // Shaded pie tin side wall
    Color cTinLight  = (Color){ 175, 184, 196, 255 };    // Metallic tin rim highlight
    Color cCrustDeep = (Color){ 148, 86, 38, 255 };      // Toasted golden-brown crust shadow
    Color cCrustMid  = (Color){ 212, 148, 74, 255 };     // Warm baked pastry dough
    Color cCrustHi   = (Color){ 242, 194, 118, 255 };    // Golden buttered top crust highlight
    Color cCherryDeep= (Color){ 118, 18, 32, 255 };      // Rich dark cherry filling
    Color cCherryMid = (Color){ 188, 32, 48, 255 };      // Glossy ruby cherry jam
    Color cCherryHi  = (Color){ 248, 115, 125, 255 };    // Syrupy cherry specular shine
    Color cSteam     = (Color){ 245, 248, 252, 135 };    // Soft warm steam wisps

    // 1. Ground / Table Contact Shadow (anchored near y=52..56 to match world plane)
    DrawEllipse((int)(x + 32.0f * s), (int)(y + 51.0f * s), 23.0f * s, 7.5f * s, cGroundShd);

    // 2. Foil / Metal Pie Pan (SNES 2.5D tapered base + rim)
    DrawEllipse((int)(x + 32.0f * s), (int)(y + 47.0f * s), 19.5f * s, 7.5f * s, cTinDark);
    DrawTriangle(
        (Vector2){ x + 10.0f * s, y + 38.5f * s },
        (Vector2){ x + 12.5f * s, y + 47.0f * s },
        (Vector2){ x + 51.5f * s, y + 47.0f * s },
        cTinDark
    );
    DrawTriangle(
        (Vector2){ x + 10.0f * s, y + 38.5f * s },
        (Vector2){ x + 51.5f * s, y + 47.0f * s },
        (Vector2){ x + 54.0f * s, y + 38.5f * s },
        cTinDark
    );
    // Tin outer lip
    DrawEllipse((int)(x + 32.0f * s), (int)(y + 38.5f * s), 22.5f * s, 10.5f * s, cTinLight);
    DrawEllipse((int)(x + 32.0f * s), (int)(y + 39.0f * s), 21.5f * s, 9.8f * s, cTinDark);

    // 3. Outer Crust Base & Glossy Cherry Filling Bed
    DrawEllipse((int)(x + 32.0f * s), (int)(y + 37.5f * s), 20.5f * s, 9.5f * s, cCrustDeep);
    DrawEllipse((int)(x + 32.0f * s), (int)(y + 36.5f * s), 18.0f * s, 8.2f * s, cCherryDeep);
    DrawEllipse((int)(x + 31.5f * s), (int)(y + 36.0f * s), 16.5f * s, 7.2f * s, cCherryMid);

    // 4. Plump Glazed Cherries Peeking Through the Lattice
    const Vector2 cherries[] = {
        { 25.0f, 34.0f }, { 32.0f, 32.5f }, { 39.0f, 34.0f },
        { 22.0f, 37.5f }, { 29.0f, 36.5f }, { 36.0f, 36.5f }, { 42.0f, 37.5f },
        { 26.5f, 39.5f }, { 33.5f, 39.5f }
    };
    for (int i = 0; i < 9; i++) {
        float cx = x + cherries[i].x * s;
        float cy = y + cherries[i].y * s;
        DrawCircleV((Vector2){ cx, cy }, 2.4f * s, cCherryDeep);
        DrawCircleV((Vector2){ cx - 0.3f * s, cy - 0.3f * s }, 2.0f * s, cCherryMid);
        DrawCircleV((Vector2){ cx - 0.8f * s, cy - 0.8f * s }, 0.7f * s, cCherryHi);
    }

    // 5. Woven Golden Lattice Pastry Strips
    // Diagonal strips (\)
    DrawLineEx((Vector2){ x + 21.0f * s, y + 31.5f * s }, (Vector2){ x + 31.0f * s, y + 42.5f * s }, 2.6f * s, cCrustDeep);
    DrawLineEx((Vector2){ x + 21.0f * s, y + 31.2f * s }, (Vector2){ x + 31.0f * s, y + 42.2f * s }, 2.0f * s, cCrustMid);

    DrawLineEx((Vector2){ x + 28.5f * s, y + 29.8f * s }, (Vector2){ x + 40.0f * s, y + 41.5f * s }, 2.6f * s, cCrustDeep);
    DrawLineEx((Vector2){ x + 28.5f * s, y + 29.5f * s }, (Vector2){ x + 40.0f * s, y + 41.2f * s }, 2.0f * s, cCrustMid);

    DrawLineEx((Vector2){ x + 36.5f * s, y + 30.8f * s }, (Vector2){ x + 45.5f * s, y + 39.0f * s }, 2.4f * s, cCrustDeep);
    DrawLineEx((Vector2){ x + 36.5f * s, y + 30.5f * s }, (Vector2){ x + 45.5f * s, y + 38.7f * s }, 1.8f * s, cCrustMid);

    // Cross-diagonal strips (/) with golden top highlights
    DrawLineEx((Vector2){ x + 18.5f * s, y + 39.0f * s }, (Vector2){ x + 28.0f * s, y + 30.2f * s }, 2.6f * s, cCrustDeep);
    DrawLineEx((Vector2){ x + 18.5f * s, y + 38.7f * s }, (Vector2){ x + 28.0f * s, y + 29.9f * s }, 2.0f * s, cCrustHi);

    DrawLineEx((Vector2){ x + 24.5f * s, y + 41.8f * s }, (Vector2){ x + 36.5f * s, y + 30.2f * s }, 2.6f * s, cCrustDeep);
    DrawLineEx((Vector2){ x + 24.5f * s, y + 41.5f * s }, (Vector2){ x + 36.5f * s, y + 29.9f * s }, 2.0f * s, cCrustHi);

    DrawLineEx((Vector2){ x + 33.0f * s, y + 42.2f * s }, (Vector2){ x + 43.5f * s, y + 32.0f * s }, 2.6f * s, cCrustDeep);
    DrawLineEx((Vector2){ x + 33.0f * s, y + 41.9f * s }, (Vector2){ x + 43.5f * s, y + 31.7f * s }, 2.0f * s, cCrustHi);

    // 6. Crimped / Fluted Outer Pastry Rim (14 golden-brown scallops around the oval)
    const Vector2 crimps[] = {
        { 32.0f, 28.2f }, { 38.5f, 28.8f }, { 44.5f, 30.8f }, { 49.0f, 33.8f },
        { 50.5f, 37.2f }, { 48.0f, 40.5f }, { 43.0f, 43.0f }, { 36.0f, 44.2f },
        { 28.0f, 44.2f }, { 21.0f, 43.0f }, { 16.0f, 40.5f }, { 13.5f, 37.2f },
        { 15.0f, 33.8f }, { 19.5f, 30.8f }, { 25.5f, 28.8f }
    };
    for (int i = 0; i < 15; i++) {
        float px = x + crimps[i].x * s;
        float py = y + crimps[i].y * s;
        DrawCircleV((Vector2){ px, py + 0.8f * s }, 2.8f * s, cCrustDeep);
        DrawCircleV((Vector2){ px, py }, 2.6f * s, cCrustMid);
        // Sunlit top-left glaze on upper-left crimps
        if (crimps[i].y <= 38.0f) {
            DrawCircleV((Vector2){ px - 0.5f * s, py - 0.6f * s }, 1.4f * s, cCrustHi);
        }
    }

    // 7. Tiny Cherry Juice Drip Over the Front Crust
    DrawCircleV((Vector2){ x + 34.5f * s, y + 45.2f * s }, 1.2f * s, cCherryMid);
    DrawCircleV((Vector2){ x + 34.5f * s, y + 46.5f * s }, 0.8f * s, cCherryDeep);

    // 8. Soft Freshly-Baked Steam Wisps Rising Above the Pie
    DrawLineEx((Vector2){ x + 25.0f * s, y + 23.0f * s }, (Vector2){ x + 23.5f * s, y + 18.5f * s }, 1.5f * s, cSteam);
    DrawLineEx((Vector2){ x + 23.5f * s, y + 18.5f * s }, (Vector2){ x + 25.5f * s, y + 14.0f * s }, 1.3f * s, cSteam);

    DrawLineEx((Vector2){ x + 33.0f * s, y + 21.5f * s }, (Vector2){ x + 34.5f * s, y + 16.5f * s }, 1.6f * s, cSteam);
    DrawLineEx((Vector2){ x + 34.5f * s, y + 16.5f * s }, (Vector2){ x + 32.5f * s, y + 11.5f * s }, 1.3f * s, cSteam);

    DrawLineEx((Vector2){ x + 40.0f * s, y + 23.5f * s }, (Vector2){ x + 39.0f * s, y + 19.0f * s }, 1.4f * s, cSteam);
    DrawLineEx((Vector2){ x + 39.0f * s, y + 19.0f * s }, (Vector2){ x + 40.5f * s, y + 15.0f * s }, 1.1f * s, cSteam);
}

// Shared helper for crisp, tapered grass blades matching your triangle style
static void DrawGrassBlade(float bx, float by, float w, float h, float lean, float s, Color col) {
    DrawTriangle(
        (Vector2){ bx - (w * 0.5f) * s, by },
        (Vector2){ bx + (w * 0.5f) * s, by },
        (Vector2){ bx + lean * s, by - h * s },
        col
    );
}

// Variation 1: Clean Meadow Grass (Base repeatable turf)
void textures_DrawGrass_01(int col, const ProgramPalette *pal) {
    (void)pal;
    float x = (float)col, y = 0.0f;
    float s = (float)TILESIZE / 64.0f;

    // Shared Meadow Palette (base + soft shade + warm sunlight highlight)
    Color cBase      = (Color){ 95, 168, 72, 255 };    // Lush mid-green turf
    Color cDark      = (Color){ 72, 136, 56, 255 };    // Soft ground shadow / base tuft
    Color cMidLight  = (Color){ 118, 192, 86, 255 };   // Sunlit grass patch
    Color cHighlight = (Color){ 152, 218, 104, 255 };  // Tip specular highlight

    // 1. Seamless Base Fill
    DrawRectangleRec((Rectangle){ x, y, 64.0f * s, 64.0f * s }, cBase);

    // 2. Soft Organic Turf Patches (kept inset from edges so borders tile cleanly)
    // DrawCircleV((Vector2){ x + 20.0f * s, y + 22.0f * s }, 11.0f * s, cMidLight);
    // DrawCircleV((Vector2){ x + 46.0f * s, y + 44.0f * s }, 12.0f * s, cMidLight);
    // DrawCircleV((Vector2){ x + 42.0f * s, y + 18.0f * s }, 8.0f * s, cDark);

    // 3. Tuft Cluster A (Top-Left)
    DrawGrassBlade(x + 14.0f * s, y + 20.0f * s, 2.6f, 7.5f, -2.0f, s, cDark);
    DrawGrassBlade(x + 16.5f * s, y + 21.0f * s, 2.8f, 9.0f,  0.5f, s, cHighlight);
    DrawGrassBlade(x + 19.0f * s, y + 20.0f * s, 2.4f, 6.5f,  2.2f, s, cMidLight);

    // 4. Tuft Cluster B (Center-Right)
    DrawGrassBlade(x + 44.0f * s, y + 32.0f * s, 2.5f, 7.0f, -1.8f, s, cDark);
    DrawGrassBlade(x + 46.5f * s, y + 33.0f * s, 3.0f, 9.5f,  0.2f, s, cHighlight);
    DrawGrassBlade(x + 49.0f * s, y + 32.0f * s, 2.4f, 6.0f,  2.0f, s, cDark);

    // 5. Tuft Cluster C (Bottom-Left)
    DrawGrassBlade(x + 22.0f * s, y + 52.0f * s, 2.6f, 6.5f, -1.5f, s, cDark);
    DrawGrassBlade(x + 24.5f * s, y + 53.0f * s, 2.8f, 8.5f,  1.0f, s, cHighlight);

    // 6. Subtle Single Accent Blades
    DrawGrassBlade(x + 33.0f * s, y + 14.0f * s, 2.2f, 5.5f,  1.2f, s, cHighlight);
    DrawGrassBlade(x + 52.0f * s, y + 54.0f * s, 2.2f, 5.5f, -1.0f, s, cHighlight);
}

// Variation 2: Wildflower & Tall Tuft Grass
void textures_DrawGrass_02(int col, const ProgramPalette *pal) {
    (void)pal;
    float x = (float)col, y = 0.0f;
    float s = (float)TILESIZE / 64.0f;

    Color cBase       = (Color){ 95, 168, 72, 255 };
    Color cDark       = (Color){ 72, 136, 56, 255 };
    Color cMidLight   = (Color){ 118, 192, 86, 255 };
    Color cHighlight  = (Color){ 152, 218, 104, 255 };
    Color cPetalWhite = (Color){ 248, 246, 232, 255 }; // Soft cream petals
    Color cPetalGold  = (Color){ 242, 202, 78, 255 };  // Warm buttercup yellow
    Color cFlowerCore = (Color){ 215, 135, 45, 255 };  // Flower center

    // 1. Seamless Base Fill
    DrawRectangleRec((Rectangle){ x, y, 64.0f * s, 64.0f * s }, cBase);

    // 2. Soft Organic Turf Patches
    // DrawCircleV((Vector2){ x + 34.0f * s, y + 26.0f * s }, 13.0f * s, cMidLight);
    // DrawCircleV((Vector2){ x + 18.0f * s, y + 46.0f * s }, 10.0f * s, cDark);

    // 3. Taller Grass Tufts framing the flowers
    DrawGrassBlade(x + 28.0f * s, y + 32.0f * s, 2.8f, 8.5f, -2.2f, s, cDark);
    DrawGrassBlade(x + 31.0f * s, y + 33.0f * s, 3.0f, 10.5f, 0.0f, s, cHighlight);
    DrawGrassBlade(x + 34.0f * s, y + 32.0f * s, 2.6f, 8.0f,  2.4f, s, cDark);

    DrawGrassBlade(x + 46.0f * s, y + 48.0f * s, 2.5f, 7.0f, -1.5f, s, cDark);
    DrawGrassBlade(x + 48.5f * s, y + 49.0f * s, 2.6f, 8.5f,  1.2f, s, cHighlight);

    DrawGrassBlade(x + 14.0f * s, y + 24.0f * s, 2.4f, 6.5f, -1.2f, s, cHighlight);

    // 4. Wildflower Cluster 1 (Cream Daisy - Center)
    Vector2 f1 = { x + 36.0f * s, y + 27.0f * s };
    DrawCircleV((Vector2){ f1.x - 2.0f * s, f1.y }, 1.7f * s, cPetalWhite);
    DrawCircleV((Vector2){ f1.x + 2.0f * s, f1.y }, 1.7f * s, cPetalWhite);
    DrawCircleV((Vector2){ f1.x, f1.y - 2.0f * s }, 1.7f * s, cPetalWhite);
    DrawCircleV((Vector2){ f1.x, f1.y + 2.0f * s }, 1.7f * s, cPetalWhite);
    DrawCircleV(f1, 1.4f * s, cFlowerCore);

    // 5. Wildflower Cluster 2 (Small Buttercups - Bottom-Left & Top-Right)
    Vector2 f2 = { x + 21.0f * s, y + 44.0f * s };
    DrawCircleV((Vector2){ f2.x - 1.5f * s, f2.y }, 1.4f * s, cPetalGold);
    DrawCircleV((Vector2){ f2.x + 1.5f * s, f2.y }, 1.4f * s, cPetalGold);
    DrawCircleV((Vector2){ f2.x, f2.y - 1.5f * s }, 1.4f * s, cPetalGold);
    DrawCircleV(f2, 1.1f * s, cFlowerCore);

    Vector2 f3 = { x + 48.0f * s, y + 17.0f * s };
    DrawCircleV((Vector2){ f3.x - 1.4f * s, f3.y }, 1.3f * s, cPetalWhite);
    DrawCircleV((Vector2){ f3.x + 1.4f * s, f3.y }, 1.3f * s, cPetalWhite);
    DrawCircleV(f3, 1.0f * s, cPetalGold);
}

// Variation 3: Pebble & Clover Patch Grass
void textures_DrawGrass_03(int col, const ProgramPalette *pal) {
    (void)pal;
    float x = (float)col, y = 0.0f;
    float s = (float)TILESIZE / 64.0f;

    Color cBase      = (Color){ 95, 168, 72, 255 };
    Color cDark      = (Color){ 72, 136, 56, 255 };
    Color cMidLight  = (Color){ 118, 192, 86, 255 };
    Color cHighlight = (Color){ 152, 218, 104, 255 };
    Color cStoneBase = (Color){ 148, 154, 158, 255 };  // Smooth slate pebble
    Color cStoneShd  = (Color){ 108, 114, 120, 255 };  // Pebble bottom shadow
    Color cStoneHi   = (Color){ 188, 194, 198, 255 };  // Pebble top highlight

    // 1. Seamless Base Fill
    DrawRectangleRec((Rectangle){ x, y, 64.0f * s, 64.0f * s }, cBase);

    // 2. Soft Organic Turf Patches
    // DrawCircleV((Vector2){ x + 22.0f * s, y + 36.0f * s }, 11.5f * s, cDark);
    // DrawCircleV((Vector2){ x + 44.0f * s, y + 22.0f * s }, 10.5f * s, cMidLight);

    // 3. Smooth Embedded Pebbles (with ground shadow + top highlight)
    // Main pebble
    DrawCircleV((Vector2){ x + 23.0f * s, y + 38.5f * s }, 3.8f * s, cDark);      // Turf shadow
    DrawCircleV((Vector2){ x + 23.0f * s, y + 37.5f * s }, 3.5f * s, cStoneShd);  // Pebble lower
    DrawCircleV((Vector2){ x + 23.0f * s, y + 36.8f * s }, 3.1f * s, cStoneBase); // Pebble body
    DrawCircleV((Vector2){ x + 22.0f * s, y + 35.8f * s }, 1.2f * s, cStoneHi);   // Specular dot

    // Secondary smaller pebble nearby
    DrawCircleV((Vector2){ x + 29.0f * s, y + 40.5f * s }, 2.3f * s, cDark);
    DrawCircleV((Vector2){ x + 29.0f * s, y + 39.8f * s }, 2.1f * s, cStoneBase);
    DrawCircleV((Vector2){ x + 28.4f * s, y + 39.1f * s }, 0.8f * s, cStoneHi);

    // 4. Little Clover Leaf Cluster (Top-Right)
    Vector2 cl = { x + 44.0f * s, y + 22.0f * s };
    DrawCircleV((Vector2){ cl.x - 2.0f * s, cl.y - 1.0f * s }, 2.0f * s, cDark);
    DrawCircleV((Vector2){ cl.x + 2.0f * s, cl.y - 1.0f * s }, 2.0f * s, cDark);
    DrawCircleV((Vector2){ cl.x, cl.y + 1.8f * s }, 2.0f * s, cDark);
    DrawCircleV((Vector2){ cl.x - 1.8f * s, cl.y - 1.2f * s }, 1.5f * s, cHighlight);
    DrawCircleV((Vector2){ cl.x + 1.8f * s, cl.y - 1.2f * s }, 1.5f * s, cHighlight);

    // 5. Grass Blades overlapping the pebbles slightly for depth
    DrawGrassBlade(x + 18.0f * s, y + 39.0f * s, 2.5f, 7.5f, -1.6f, s, cDark);
    DrawGrassBlade(x + 20.2f * s, y + 40.0f * s, 2.6f, 9.0f,  0.8f, s, cHighlight);

    DrawGrassBlade(x + 46.0f * s, y + 49.0f * s, 2.6f, 7.0f, -1.4f, s, cDark);
    DrawGrassBlade(x + 48.5f * s, y + 50.0f * s, 2.8f, 8.5f,  1.0f, s, cHighlight);

    DrawGrassBlade(x + 16.0f * s, y + 16.0f * s, 2.4f, 6.5f,  1.2f, s, cMidLight);
}
