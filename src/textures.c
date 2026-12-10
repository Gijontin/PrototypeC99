#include "textures.h"

Texture2D t2d_cheese; 

void textures_Init() {
    t2d_cheese = LoadTexture("C:/Users/Admin/Projects/Prototype_C99/assets/cheese.png");
}

void textures_DInit() {
    UnloadTexture(t2d_cheese);
}