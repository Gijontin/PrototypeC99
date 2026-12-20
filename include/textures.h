#ifndef TEXTURES_H
#define TEXTURES_H

#include "raylib.h"
#include "UI.h"

//forward declaration to solve header circular dependancies...
typedef struct ProgramPalette ProgramPalette;

extern RenderTexture2D PG_canvas;
extern Texture2D t2d_cheese;
extern Texture2D t2d_speedBuff;
extern Texture2D t2d_daBomb;

void textures_proceduralGeneration(const ProgramPalette *pal);
void textures_RebakeRenderPalette(const ProgramPalette *pal);
void textures_Init();
void textures_DInit();

void textures_DrawSword(const ProgramPalette *pal);
void textures_DrawWall(const ProgramPalette *pal);
void textures_DrawBomb(const ProgramPalette *pal);
void textures_DrawCheese(const ProgramPalette *pal);
void textures_DrawPotion(const ProgramPalette *pal);
void textures_DrawKeith(const ProgramPalette *pal);

#endif