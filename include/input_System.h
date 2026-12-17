#ifndef INPUT_SYSTEM_H
#define INPUT_SYSTEM_H

#include "raylib.h"
#include "movement_Component.h"
#include "world.h"
#include "activation_System.h"

Vector2 input_GetDirection();
void input_RequestActivate(World *world, int id);
bool isSprinting();
void inputSystem_Update(World *world);

#endif