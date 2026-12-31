#ifndef DEV_TOOLS_H
#define DEV_TOOLS_H

#include "raylib.h"
#include "world.h"
#include "shapes.h"

Circle dt_TransformToCircle(World *world, int id);
void dt_DrawCircle(Circle c, Color color);
Vector2 dt_GetCenterV2(const World *world, int id);
void draw_TextureProLB(const Texture2D *currentTextureAtlas, const World *world, Entity id);

#endif