#include "textures.h"

Texture2D t2d_cheese;
Texture2D t2d_speedBuff;
Texture2D t2d_daBomb;

void textures_Init() {
    t2d_cheese    = LoadTexture("C:/Users/Admin/Projects/Prototype_C99/assets/cheese.png");
    t2d_speedBuff = LoadTexture("C:/Users/Admin/Projects/Prototype_C99/assets/speed_potion.png");
    t2d_daBomb    = LoadTexture("C:/Users/Admin/Projects/Prototype_C99/assets/daBomb.png");
}

void textures_DInit() {
    UnloadTexture(t2d_cheese);
    UnloadTexture(t2d_speedBuff);
}