#ifndef ACTIVATION_SYSTEM_H
#define ACTIVATION_SYSTEM_H

#include "raylib.h"
#include "world.h"
#include "player.h"

void activation_request(Entity userID);
void activation_Updater(World *world);

#endif