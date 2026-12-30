#include <math.h>
#include "entity_Factory.h"
#include "textures.h"
#include "audio.h"

CoolDownTimer spawnTimer_cheese = {
    .timeLapsed = 0.0f,
    .timer = 2.5f,
};
CoolDownTimer spawnTimer_dabomb = {
    .timeLapsed = 0.0f,
    .timer = 8.0f,
};
CoolDownTimer spawnTimer_playerboost = {
    .timeLapsed = 0.0f,
    .timer = 10.0f,
};

void entity_createWall(World *world, Vector2 position) {
    Entity wall = world_CreateEntity(world);
        world->transforms[wall] = (transform_Component) {
            .position = position,
            .size = {TILESIZE, TILESIZE},
            .rotation = 0.0f
        };
        world->colliders[wall] = (collider_Component) {
            .collisionBox = (Rectangle){
                    world->transforms[wall].position.x,
                    world->transforms[wall].position.y,
                    world->transforms[wall].size.x,
                    world->transforms[wall].size.y,
                },
            .isImmovable = true,
            .isTrigger = false,
            };
        world->renders[wall] = (render_Component) {
            .color = RED,
            .isVisible = true,
            .type = RND_PGT,
            .pgt_Enum = PGT_HEDGEWALL_H,
            .texture = NULL,
            .zIndex = 0,
            };
        world->masks[wall] = 
            COMP_TRANSFORM | COMP_COLLIDER | COMP_RENDER;
}
void entity_createEnemy(World *world, Vector2 position) {
    Entity enemy = world_CreateEntity(world);

    //TRANSFORM
    world->transforms[enemy] = (transform_Component) {
        .position = position,
        .size = {TILESIZE, TILESIZE},
        .rotation = 0.0f, //upwardsfacing renders points to the right 
    };

    //MOVEMENT
    world->movements[enemy] = (movement_Component) {
        .canMove = true,

        .direction = {0, 0},
        .velocity = {0, 0},
        .speed = 2.0f,
        .speedMultiplier = 1.5f,

        .isProjectile = false,
        .angle = {0, 0}, //with the formula for projectiles i movement_System behöver bara .y randomize:as mellan 0.0f till 1.0f för att få fi
    };

    //COLLISION
    world->colliders[enemy] = (collider_Component) {
        .collisionBox = (Rectangle) {
            world->transforms[enemy].position.x,
            world->transforms[enemy].position.y,
            world->transforms[enemy].size.x,
            world->transforms[enemy].size.y
        },
        .isImmovable = true,
        .isTrigger = false,
    };

    //AI-BEHAVIOUR(S) PART
    world->aicomps[enemy] = (AI_Component) {
        .defaultState = AI_PATROL,
        .state = AI_PATROL,
        .stateTimer = 0.0f,
        .target = INVALID_ENTITY, //using uint32 max value (instead), since player is pre-defined as entity ID = 0...
    };
    world->patrols[enemy] = (patrol_Component) {
        .startPosition = position,
        .endPosition = world_TileInputToPosition(1, 1),
    };
    world->patrols[enemy].currentDestination = world->patrols[enemy].endPosition; //note, important to init straight after the comp

    world->hostiles[enemy] = (hostile_Component) {
        .isActive = false, //mainly just for debug check (as of now)
        .aggroRange = TILESIZE * 2.5,
        .trackingRange = TILESIZE * 3,
        .attackRange = 5.0f,
    };

    //RENDER
    world->renders[enemy] = (render_Component) {
        .color = WHITE,
        .isVisible = true,
        .type = RND_PGT,
        .pgt_Enum = PGT_MALECHAR,
        .texture = NULL,
        .zIndex = 0,
    };

    //BITMASKS
    world->masks[enemy] =
    COMP_TRANSFORM | COMP_MOVEMENT | COMP_COLLIDER | COMP_RENDER | COMP_AI | COMP_HOSTILE | COMP_PATROL;
}

void entity_createDaBomb(World *world, Vector2 position) {
    Entity bomb = world_CreateEntity(world);
        world->transforms[bomb] = (transform_Component) {
            .position = position,
            .size = {TILESIZE, TILESIZE},
            .rotation = 0.0f
        };
        world->movements[bomb] = (movement_Component) {
            .direction = {0, 0},
            .velocity = {0, 0},
            .angle = {0, 0}, //with the formula for projectiles i movement_System behöver bara .y randomize:as mellan 0.0f till 1.0f för att få fi
            .speed = 6.0f,
            .speedMultiplier = 1.0f,
            .canMove = true,
            .isProjectile = true,
        };
    //Logic almost work, except the angles become static...
        
    //skjut bara till höger om du är inom 10% av breddområdet || skjut bara till vänster om du är över 90% av breddområdet
    // ANNARS skjut randomly till vänster/höger
        if (world->transforms[bomb].position.x < (float)(SCREENWIDTH * 0.1f) || world->transforms[bomb].position.x > (float)(SCREENWIDTH * 0.9f)) {
            world->movements[bomb].direction.x = (position.x < (SCREENWIDTH * 0.5f)) ? 1.0f : -1.0f;
        } else {
            world->movements[bomb].direction.x = (GetRandomValue(0, 1) == 1) ? 1.0f : -1.0f;
        }
        //bestämmer om du skjuter uppåt eller nedåt
        world->movements[bomb].direction.y = (position.y < (SCREENHEIGHT * 0.5f)) ? 1.0f : -1.0f;

        //random vinkel, ex: du skjuter till uppåt-höger men i hur många graders vinkel...?
            //angles utgör procent, och omfånget är på 180 grader vinkel (vänster-till-höger)
        world->movements[bomb].angle.x = (float)GetRandomValue(0.0f, 1000.0f) / 1000.0f;
        world->movements[bomb].angle.y = (float)GetRandomValue(0.0f, 1000.0f) / 1000.0f;

        world->colliders[bomb] = (collider_Component) {
            .collisionBox = (Rectangle){
                    world->transforms[bomb].position.x,
                    world->transforms[bomb].position.y,
                    world->transforms[bomb].size.x,
                    world->transforms[bomb].size.y,
                },
            .isImmovable = false,
            .isTrigger = true,
            };
    //TRIGGER EFFECT
        world->triggers[bomb] = (triggerEffect_Component) {
            .triggerCallback = &testFunctionBomb,
            .soundEffect = &bomb_explosion,
        };
    //RENDER COMP
        world->renders[bomb] = (render_Component) {
            .color = BLACK,
            .isVisible = true,
            .type = RND_PGT,
            .pgt_Enum = PGT_BOMB,
            .texture = &t2d_daBomb,
            .zIndex = 0,
            };
        world->masks[bomb] = 
            COMP_TRANSFORM | COMP_COLLIDER | COMP_RENDER | COMP_MOVEMENT | COMP_TRIGGEREFFECT;
}
void entity_createBIGCHEESE(World *world, Vector2 position) {
    Entity cheese = world_CreateEntity(world);
    //TRANSFORM (POSITIONS)
        world->transforms[cheese] = (transform_Component) {
            .position = position,
            .size = {TILESIZE, TILESIZE},
            .rotation = 0.0f
        };
    //COLLISION (HIT/HURT-BOXES & bools)
        world->colliders[cheese] = (collider_Component) {
            .collisionBox = (Rectangle){
                    world->transforms[cheese].position.x,
                    world->transforms[cheese].position.y,
                    world->transforms[cheese].size.x,
                    world->transforms[cheese].size.y,
                },
            .isImmovable = false,
            .isTrigger = true,
            };
    //TRIGGERS (Function callbacks on trigger)
        world->triggers[cheese] = (triggerEffect_Component) {
            .triggerCallback = &testFunction,
            .soundEffect = &monch,
        };
    //LIFE_DURATION
        world->lifedurs[cheese] = (lifeDuration_Component){
            .remainingDuration = 3.0f
        };
    //RENDERING
        world->renders[cheese] = (render_Component) {
            .color = YELLOW,
            .isVisible = true,
            .type = RND_PGT,
            .pgt_Enum = PGT_CHEESE,
            .texture = &t2d_cheese,
            .zIndex = 0,
            };
    //BITMASKS
        world->masks[cheese] = 
            COMP_TRANSFORM | COMP_COLLIDER | COMP_RENDER | COMP_TRIGGEREFFECT | COMP_LIFEDURATION;
}
void entity_createHeart(World *world, Vector2 position){
    Entity heart = world_CreateEntity(world);

    //TRANSFORM
    world->transforms[heart] = (transform_Component) {
        .position = position,
        .size = {TILESIZE, TILESIZE},
        .rotation = 0.0f,
    };
    //COLLISION
    world->colliders[heart] = (collider_Component) {
        .collisionBox = (Rectangle) {
            world->transforms[heart].position.x,
            world->transforms[heart].position.y,
            world->transforms[heart].size.x,
            world->transforms[heart].size.y,
        },
        .isImmovable = false,
        .isTrigger = true,
    };

    world->activates[heart] = (activation_Component) {
        .activationField = (Circle){
            .center = 
                {world->transforms[heart].position.x + (world->transforms[heart].size.x * 0.5f),
                world->transforms[heart].position.y - (world->transforms[heart].size.y * 0.5f)},
            .radiusSize = TILESIZE * 1.5f,
        },
        .canActivate = true,
        .isActivated = false,
        .function = &entity_activateHealthRestore,
    };
    //CREATE AN ACTIVATION COMPONENT, SIMILAR TO TRIGGER COMP BUT INSTEAD OF AUTO-TRIGGERING AN EFFECT UPON COLLISION
    //IT REACTS TO AN ACTIVATION KEY IF PLAYER WITHIN ITS ACTIVATION FIELD
    //ACTIVATION-FIELD (Circle or Rectangle) > FUNCTION POINTER FOR USE-EFFECT >
    
    //RENDER
    world->renders[heart] = (render_Component) {
        .color = RED,
        .type = RND_PGT,
        .pgt_Enum = PGT_POTION,
        .texture = NULL,
        .isVisible = true,
        .zIndex = 0,
    };
    //MASK
    world->masks[heart] = 
    COMP_TRANSFORM /* | COMP_COLLIDER */ | COMP_ACTIVATION /* | COMP_TRIGGEREFFECT */ | COMP_RENDER;

}
void entity_Potion(World *world, Vector2 position) {
    Entity potion = world_CreateEntity(world);

    //TRANSFORM
    world->transforms[potion] = (transform_Component){
        .position = position,
        .rotation = 0.0f,
        .size = {TILESIZE, TILESIZE},
    };
    //COLLIDE
    world->colliders[potion] = (collider_Component) {
        .collisionBox = (Rectangle){
                world->transforms[potion].position.x,
                world->transforms[potion].position.y,
                world->transforms[potion].size.x,
                world->transforms[potion].size.y,
            },
        .isImmovable = false,
        .isTrigger = true,
        };
    //TRIGGER
    world->triggers[potion] = (triggerEffect_Component){
        .triggerCallback = &test_applyBuff,
        .soundEffect = &pop,
    };
    //RENDER
    world->renders[potion] = (render_Component){
        //.type = RND_SPRITE,
        //.texture = &t2d_speedBuff,
        .type = RND_PGT,
        .pgt_Enum = PGT_SPEEDBOOTS,
        .isVisible = true,
        .zIndex = 0,
        .color = GREEN,
    };
    //MASKS
    world->masks[potion] =
    COMP_TRANSFORM | COMP_COLLIDER | COMP_TRIGGEREFFECT | COMP_RENDER;
}
void entity_shootProjectile(World *world, Vector2 shooterposition, Vector2 targetposition) {
    Entity projectile = world_CreateEntity(world);
    //TRANSFORM
    world->transforms[projectile] = (transform_Component) {
        .position = {shooterposition.x + (TILESIZE * 0.25f), shooterposition.y - (TILESIZE * 0.25f)}, //centering formula, should depend on shooter ID's x/y transform.size later on
        .size = {(TILESIZE * 0.5f), (TILESIZE * 0.5f)},
        .rotation = 0.0f, //upwardsfacing renders points to the right 
    };
    //MOVEMENT
    world->movements[projectile] = (movement_Component) {
        .direction = {0, 0},
        .velocity = {0, 0},
        .angle = {0, 0}, //with the formula for projectiles i movement_System behöver bara .y randomize:as mellan 0.0f till 1.0f för att få fi
        .speed = 6.0f,
        .speedMultiplier = 1.0f,
        .canMove = true,
        .isProjectile = true,
    };
        //MOVE-MATH
        float deltaX = targetposition.x - shooterposition.x; //om summan blir under 0 vet vi målet är till höger eller vänster...
        float deltaY = targetposition.y - shooterposition.y; //om summan blir under 0 vet vi målet är över eller under...
            //bestäm riktning tack vare deltavärdena:
            world->movements[projectile].direction.x = (deltaX >= 0.0f) ? 1.0f : -1.0f;
            world->movements[projectile].direction.y = (deltaY >= 0.0f) ? 1.0f : -1.0f;

        //räkna ut angle's procentuella vinkling genom att räkna ut deltornas absoluta värde (absolute value betyder att de skiter i om talet är negativt och gör det positivt)
        float maxVal = fmaxf(fabsf(deltaX), fabsf(deltaY));

        if (maxVal > 0.00001f) {
            world->movements[projectile].angle.x = fabsf(deltaX) / maxVal;
            world->movements[projectile].angle.y = fabsf(deltaY) / maxVal;
        } else {
            world->movements[projectile].angle.x = 0.0f;
            world->movements[projectile].angle.y = 0.0f;
        }

        //rotation för render_System's vinkling... (den antar att något är höger pekande så addera först 90 grader för en pil som är renderad att peka upp...)
        world->transforms[projectile].rotation = (atan2f(deltaY, deltaX) * RAD2DEG) + 90;

    //COLLIDE
    world->colliders[projectile] = (collider_Component) {
        .collisionBox = (Rectangle) {
            world->transforms[projectile].position.x,
            world->transforms[projectile].position.y,
            world->transforms[projectile].size.x,
            world->transforms[projectile].size.y
        },
        .isImmovable = false,
        .isTrigger = true,
    };
    //TRIGGER
    world->triggers[projectile] = (triggerEffect_Component) {
        .triggerCallback = NULL,
        .soundEffect = &bomb_explosion,
    };
    //RENDER
    world->renders[projectile] = (render_Component) {
        .color = GREEN,
        .isVisible = true,
        .type = RND_PGT,
        .pgt_Enum = PGT_AXE,
        .texture = NULL,
        .zIndex = 0,
    };
    //MASK FLAGS
    world->masks[projectile] =
    COMP_TRANSFORM | COMP_MOVEMENT | COMP_COLLIDER | COMP_RENDER;
}
void entity_buildWalls(World *world) {
    for (int row = 1; row < MAX_ROWS - 1; row++){
        entity_createWall(world, (Vector2){(0), (1 + row) * TILESIZE});
        entity_createWall(world, (Vector2){TILESIZE * (MAX_COLS - 1), (1 + row) * TILESIZE});
    }
    for (int col = 0; col < MAX_COLS; col++){
        entity_createWall(world, (Vector2){(col * TILESIZE), TILESIZE});
        entity_createWall(world, (Vector2){(col * TILESIZE), MAX_ROWS * TILESIZE});
    }
}
void test_applyBuff(World *world, Entity self, Entity target) {
    //guard checks for COMP_ and shit
    //destroy self
    if (world_DestroyEntity(world, self)) {
        if ((world->masks[target] & COMP_MOVEMENT) == COMP_MOVEMENT) {
            if (world->triggers[self].soundEffect != NULL) {
                audio_playSoundPitchVariation(*world->triggers[self].soundEffect);
            }
            //apply component to entity through adding id to comp and an additional mask to correct id'd mask
            world->speedbuffs[target] = (speedBuff_Component) {
                .speedMultiplier = 1.5,
                .remainingDuration = 2.0,
            };
            //APPEND BITMASKS WITH AN ADDITIONAL COMP
            world->masks[target] |= COMP_SPEEDBUFF;
        }

    }
}
void testFunction(World *world, Entity self, Entity other) {
    int skibbidi = other; // (WORKAROUND:) compiler settings do be bitching if I don't use all parameters, but I probably do need those compiler stödhjul såatteh...
    if (((world->masks[other] & COMP_PLAYER_INPUT) == COMP_PLAYER_INPUT) && world_DestroyEntity(world, self)) {
        world_scoreIncrease(world, 1);
        if (world->triggers[self].soundEffect != NULL) {
            audio_playSoundPitchVariation(*world->triggers[self].soundEffect);
        }
    }
}

void entity_FunctionTimer(void (*functionName)(World *, Vector2), World *w, Vector2 pos, CoolDownTimer *cdtimer, float deltaValue){

    cdtimer->timeLapsed += deltaValue;

    if (cdtimer->timeLapsed >= cdtimer->timer) {
        cdtimer->timeLapsed = 0.0f;
        functionName(w, pos);
    }
}
void entity_activateHealthRestore(World *world, Entity self, Entity user) {
    if (world_DestroyEntity(world, self)) {
        world->healths[user].maxHealth += 1;
        world->healths[user].health += 1;
    }
}
void testFunctionBomb(World *world, Entity self, Entity other) {
    if (world_DestroyEntity(world, self)) {
        
        entity_loseHealth(world, other);
        if (world->triggers[self].soundEffect != NULL) {
            audio_playSoundPitchVariation(*world->triggers[self].soundEffect);
        }
    }
}
void entity_loseHealth(World *world, Entity this) {
    if ((world->masks[this] & COMP_HEALTH) == COMP_HEALTH) {
        world->healths[this].health -= 1;

        if (world->healths[this].health <= 0) {
            world->masks[this] = COMP_DEAD;
        }
    }

}