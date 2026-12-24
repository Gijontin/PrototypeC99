#ifndef RENDER_COMPONENT_H
#define RENDER_COMPONENT_H 

#include "raylib.h"
#include "textures.h"

typedef enum {
    RND_CIRCLE,
    RND_REC,
    RND_SPRITE,
    RND_PGT, // pgt = procedural texture generation
} RENDER_TYPE;

typedef struct {
    Color color;
    RENDER_TYPE type;
    ProceduralTextureEnum pgt_Enum;
    Texture2D *texture;
    int zIndex;
    bool isVisible;
} render_Component;


#endif