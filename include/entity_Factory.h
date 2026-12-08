#ifndef ENTITY_FACTORY_H
#define ENTITY_FACTORY_H

#include <stdio.h> //bra för att få tag på 'NULL', lol mannen
#include "raylib.h"
#include "config.h"
#include "world.h"

void entity_createWall(World *world, Vector2 position);
void entity_createEnemy(World *world, Vector2 position);
void entity_createDaBomb(World *world, Vector2 position);
void entity_createBIGCHEESE(World *world, Vector2 position);
void entity_createProjectile(World *world, Vector2 shooterposition, Vector2 targetposition);
void entity_playerBoost(World *world, Vector2 position);
void entity_buildWalls(World *world);

void test_applyBuff(World *world, Entity self, Entity target);
void testFunction(World *world, Entity self, Entity other);
void testFunctionBomb(World *world, Entity self, Entity other);
void entity_loseHealth(World *world, Entity this);

#endif