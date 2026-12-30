#ifndef PROJECT_H
#define PROJECT_H

/*

    MAIN INTENT TO JUST BE FOR main.c TO BE ABLE TO RECOGNISE EVERYTHING

*/

// Standard Lib. headers
#include <stdio.h>
#include <time.h>

// 3rd Party Standard Lib. headers
#include "raylib.h"

// My own core headers (utility, configs, globals etc...)
#include "config.h"
#include "gameState.h"
#include "textures.h"
#include "cursor.h"
#include "audio.h"
#include "player.h"


// ECS Components (technically probably doesn't need this, mostly just the systems accessing these)
#include "hostile_Component.h"
#include "AI_Component.h"
#include "triggerEffect_Component.h"
#include "speedBuff_Component.h"
#include "transform_Component.h"
#include "triggerEffect_Component.h"
#include "activation_Component.h"
#include "movement_Component.h"
#include "render_Component.h"
#include "health_Component.h"
#include "lifeDuration_Component.h"

//Factories
#include "entity_Factory.h"

// System/Modules (kom ihåg att ha dem i rätt ordning av dependancies)
#include "AI_System.h"
#include "speedBuff_System.h"
#include "lifeDuration_System.h"
#include "input_System.h"
#include "movement_System.h"
#include "collision_System.h"
#include "activation_System.h"
#include "resolve_System.h"
#include "render_System.h"
#include "dialogues.h"
#include "world.h"


// Generella macros eller något

#define PROJECT_VERSION "0.0.1"
// #define TILE64 64

#endif