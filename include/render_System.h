#ifndef RENDER_SYSTEM_H
#define RENDER_SYSTEM_H

#include "raylib.h"
#include "UI.h"
#include "world.h"

//forward declaration from UI.h
typedef struct ProgramPalette ProgramPalette;

void renderSystem_Draw(const Texture2D *currentTextureAtlas, const World *world, const ProgramPalette *pal);

#endif