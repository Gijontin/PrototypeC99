#ifndef RENDER_SYSTEM_H
#define RENDER_SYSTEM_H

#include "raylib.h"
#include "UI.h"
#include "transform_Component.h"
#include "render_Component.h"
#include "world.h"

//forward declaration from UI.h
typedef struct ProgramPalette ProgramPalette;

void renderSystem_Draw(const Texture2D *currentTextureAtlas, const World *world, const ProgramPalette *pal);
//void renderSystem_Draw(const transform_Component *tc, const render_Component *rc);

#endif