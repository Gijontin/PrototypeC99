#ifndef TEXTURES_H
#define TEXTURES_H

#include "raylib.h"


//forward declaration to solve header circular dependancies...
typedef struct ProgramPalette ProgramPalette;

typedef void (*procedurallyGeneratedTexture)(int col, const ProgramPalette *pal);

typedef enum ProceduralTextureEnum { //must align with the order I assign functions to "procedurallyGeneratedTexture TileTextureFn[]"
    PGT_NONE,
    PGT_WALL,
    PGT_SWORD,
    PGT_AXE,
    PGT_BOMB,
    PGT_ARROW,
    PGT_CHEESE,
    PGT_POTION,
    PGT_KEITH,
    PGT_SPEEDBOOTS,
    PGT_MALECHAR,
    PGT_FEMALECHAR,
    PGT_BUSH,
    PGT_RACCOON,
    PGT_HEDGEWALL_H,
    PGT_HEDGEWALL_V,
    PGT_HEDGEWALL_P,
    PGT_HEDGEWALL_X,
    PGT_HEDGEWALL_EC_U,
    PGT_HEDGEWALL_EC_S,
    PGT_HEDGEWALL_T_U,
    PGT_HEDGEWALL_T_S,
    PGT_HEDGEWALL_C_TL,
    PGT_HEDGEWALL_C_TP,
    PGT_HEDGEWALL_C_BL,
    PGT_HEDGEWALL_C_BR,
    PGT_BOULDER_01,
    PGT_BOULDER_02,
    PGT_BOULDER_03,
    PGT_BOULDER_04,
    PGT_CHEERYPIE,
    PGT_GRASS_01,
    PGT_GRASS_02,
    PGT_GRASS_03,
} ProceduralTextureEnum;

extern RenderTexture2D PG_canvas;
extern const RenderTexture2D *PG_currentTextureAtlas;

extern Texture2D t2d_cheese;
extern Texture2D t2d_speedBuff;
extern Texture2D t2d_daBomb;

void textures_proceduralGeneration(const ProgramPalette *pal);
void textures_RebakeRenderPalette(const ProgramPalette *pal);
void textures_Init();
void textures_DInit();

void textures_DrawNone(int col, const ProgramPalette *pal);
void textures_DrawSword(int col, const ProgramPalette *pal);
void textures_DrawWall(int col, const ProgramPalette *pal);
void textures_DrawBomb(int col, const ProgramPalette *pal);
void textures_DrawCheese(int col, const ProgramPalette *pal);
void textures_DrawPotion(int col, const ProgramPalette *pal);
void textures_DrawKeith(int col, const ProgramPalette *pal);
void textures_DrawSpeedBoots(int col, const ProgramPalette *pal);
void textures_DrawMaleCharacter(int col, const ProgramPalette *pal);
void textures_DrawFemaleCharacter(int col, const ProgramPalette *pal);
void textures_DrawAxe(int col, const ProgramPalette *pal);
void textures_DrawArrow(int col, const ProgramPalette *pal);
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



#endif