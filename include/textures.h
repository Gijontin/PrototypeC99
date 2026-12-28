#ifndef TEXTURES_H
#define TEXTURES_H

#include "raylib.h"


//forward declaration to solve header circular dependancies...
typedef struct ProgramPalette ProgramPalette;

typedef void (*procedurallyGeneratedTexture)(int col, const ProgramPalette *pal);

typedef enum ProceduralTextureEnum { //must align with the order I assign functions to "procedurallyGeneratedTexture TileTextureFn[]"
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

#endif