#ifndef RESOLVE_SYSTEM_H
#define RESOLVE_SYSTEM_H

#include "raylib.h"
#include "transform_Component.h"
#include "collider_Component.h"
#include "world.h"

void resolveSystem_Update(World *world);
typedef void (*triggerEffectCallback)(World *world, Entity self, Entity other);

#endif