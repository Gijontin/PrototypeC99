#ifndef WORLD_H
#define WORLD_H

#include <stdint.h>
#include "config.h"

//general position/movement/health
#include "transform_Component.h"
#include "movement_Component.h"
#include "collider_Component.h"
#include "health_Component.h"

//NPC/AI shid
#include "AI_Component.h"
#include "hostile_Component.h"
#include "patrol_Component.h"

//triggers and activation
#include "triggerEffect_Component.h"
#include "lifeDuration_Component.h"
#include "speedBuff_Component.h"
#include "activation_Component.h" //this needs be in the latter include order, otherwise it throws a fit

//rendering
#include "render_Component.h"

#define MAX_ENTITIES 256

typedef uint32_t Entity;
/* 
-- bit-shift:ade enum värden som agerar som flaggor för vilka components en entity har och inte har --

(man ser hur man bit-shiftar 1:an till vänster med '<<' och ett nummer )
Hur många decimaler varje enum har och Binary-koden i samma ordningsföljd som enum deklarationen, tack vare bit-shifting då:
0, 0000
1, 0001
2, 0010
4, 0100
8, 1000
*/
typedef enum {
    COMP_NONE           = 0,
    COMP_DEAD           = 1 << 0,
    COMP_TRANSFORM      = 1 << 1,
    COMP_MOVEMENT       = 1 << 2,
    COMP_RENDER         = 1 << 3,
    COMP_PLAYER_INPUT   = 1 << 4,
    COMP_COLLIDER       = 1 << 5,
    COMP_TRIGGEREFFECT  = 1 << 6,
    COMP_HEALTH         = 1 << 7,
    COMP_LIFEDURATION   = 1 << 8,
    COMP_SPEEDBUFF      = 1 << 9,
    COMP_ACTIVATION     = 1 << 10,
    COMP_AI             = 1 << 11,
    COMP_HOSTILE        = 1 << 12,
    COMP_PATROL         = 1 << 13,
} componentMask;

typedef struct {
    Entity A;
    Entity B;
} collisionPair;

typedef struct {
    Entity self;
    Entity activator;
} activationPair;

typedef struct {
    uint16_t ground[MAX_COLS * MAX_ROWS]; //layer 0, bottom-most - like grass tiles and or dirt etc, everything's gonna render on top of it...
    //there is no layer 1 yet, technically most entities are gonna live here without needing the actual array to do so...
    uint16_t overhead[MAX_COLS * MAX_ROWS]; //layer 2, stuff that's always gonna be on top of overlapping, like UI and/or treecrowns, top of buildings etc
} TileGrid;
/*
typedef struct World {} World;

    ISTÄLLET FÖR:

typedef struct {} World; (anonym deklaration) 

    GÖR ATT MAN KAN "forward declare" STRUCTS/VARIABLES I ANDRA HEADERS UTAN ATT BEHÖVA
    ANVÄNDA #include "headername.h" - VILKET ÄR ETT FETT NAJS SÄTT ATT UNDVIKA ATT HÅLLA PÅ MED CIRCULAR #include LOOPS

- Bästa exemplet hur det används utan #include finnes i headern: triggerEffect_Component.h
*/
typedef struct World {
    /* Kolla in "sparse set" konceptet i framtiden för infinite component composition över bitmask med bara 32/64 flaggor...*/
    Vector2 worldGrid[MAX_COLS * MAX_ROWS];
    TileGrid TheGrid;

//COMPONENTS
    transform_Component transforms[MAX_ENTITIES];
    collider_Component colliders[MAX_ENTITIES];
    movement_Component movements[MAX_ENTITIES];
    health_Component healths[MAX_ENTITIES];

    AI_Component aicomps[MAX_ENTITIES];
    hostile_Component hostiles[MAX_ENTITIES];
    patrol_Component patrols[MAX_ENTITIES];

    triggerEffect_Component triggers[MAX_ENTITIES];
    activation_Component activates[MAX_ENTITIES];
    speedBuff_Component speedbuffs[MAX_ENTITIES];
    lifeDuration_Component lifedurs[MAX_ENTITIES];

    render_Component renders[MAX_ENTITIES];
    collisionPair collisionpairs[MAX_ENTITIES * 2]; // "* 2" you know why...
    uint32_t masks[MAX_ENTITIES];

    activationPair activePair[MAX_ENTITIES * 2];
    Entity ActivationResolveList[MAX_ENTITIES];
    int activationResolveCounter;

    uint32_t entityHighWaterCount;
    uint32_t collisionPairBuffer;
    uint32_t scoreTracker;
} World;

/*
masks use case exempel:

playern har de flesta components, och flertal bits får plats i ett element så:
world.masks[player] = COMP_TRANSFORM | COMP_MOVEMENT | COMP_RENDER | COMP_PLAYER_INPUT;

låt oss säga att en vägg-entitet fått id:t '3':
world.masks[3] = COMP_TRANSFORM | COMP_RENDER; //då har den bara transform för position och render för att ritas i programmet
*/

void world_Init(World *world);
Entity world_CreateEntity(World *world);
bool world_DestroyEntity(World *world, Entity id);
void world_CubeWallFloorSpawner(World *world);
void world_Debug(const World *world, bool show);
void world_displayScore(const World *world);
void world_ClearDeadEntities_Update(World *world);
void world_InitGroundFloor(World *world);
void world_RenderGroundFloor(const Texture2D *currentTextureAtlas, const World *world);

//static skapar en tillgänglig kopia för alla som använder headern och inline gör nått skit så att matten används och körs direkt ifrån headern eller nått
//ska vara effektivare när det är små kalkulationer som görs...
static inline Vector2 world_TileInputToPosition(uint32_t col, uint32_t row) {
    
    if (col >= MAX_COLS || row >= MAX_ROWS) {return (Vector2){0, 0};}

    return (Vector2){col * TILESIZE, (row + 1) * TILESIZE};
}
static inline Vector2 world_SnapPosToTile(Vector2 position) {
    //effectively just a snap-2-tile anchor function shid

    //bad LLM om en sjukare lösning på min simpla guard med samma effekt and it delivered:
        //så, med en dubbel-typecast FRÅN SIGNED(int32_t) TILL UNSIGNED(uint32_t) - ORDNINGEN LÄSES INNIFRÅN OCH UT - så blir negative (tal) floats integer overflows till typ max summan vilket är långt över screen-height/-width
        //samtidigt som att en unsigned type inte tillåter värde under 0 så det blir en position < 0 check samtidigt ...sjukt, indeed
    if ((uint32_t)(int32_t)position.x >= SCREENWIDTH || (uint32_t)(int32_t)position.y >= SCREENHEIGHT) {return (Vector2){0, 0};}

    uint32_t col = (uint32_t)(position.x / TILESIZE);
    uint32_t row = (uint32_t)(position.y / TILESIZE);

    return (Vector2){col * TILESIZE, (row + 1) * TILESIZE};
}
static inline void world_scoreIncrease(World *world, uint32_t points){
    world->scoreTracker += points;
}
#endif