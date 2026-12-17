#ifndef ENTITY_FACTORY_H
#define ENTITY_FACTORY_H

#include <stdio.h> //bra för att få tag på 'NULL', lol mannen
#include "raylib.h"
#include "config.h"
#include "world.h"

typedef struct {
    const float timer;
    float timeLapsed;
} CoolDownTimer;

extern CoolDownTimer spawnTimer_cheese;
extern CoolDownTimer spawnTimer_dabomb;
extern CoolDownTimer spawnTimer_playerboost;

void entity_createWall(World *world, Vector2 position);
void entity_createEnemy(World *world, Vector2 position);
void entity_createDaBomb(World *world, Vector2 position);
void entity_createBIGCHEESE(World *world, Vector2 position);
void entity_createHeart(World *world, Vector2 position);
void entity_createProjectile(World *world, Vector2 shooterposition, Vector2 targetposition);
void entity_playerBoost(World *world, Vector2 position);
void entity_buildWalls(World *world);

void entity_FunctionTimer(void (*functionName)(World *, Vector2), World *w, Vector2 pos, CoolDownTimer *cdtimer, float deltaValue);

void test_applyBuff(World *world, Entity self, Entity target);
void testFunction(World *world, Entity self, Entity other);
void testFunctionBomb(World *world, Entity self, Entity other);
void entity_activateHealthRestore(World *world, Entity self, Entity user);
void entity_loseHealth(World *world, Entity this);

#endif