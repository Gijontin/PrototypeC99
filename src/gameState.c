#include "gameState.h"

//demo, game state (build into a init/handler system-function later...)
GameState Game = {
    .current = STATE_MENU,
    .previous = STATE_NONE
};

void setStateToGame(void *dataInput){
    
    GameState *mode = (GameState *)dataInput; //casts void-input to the intended type

    //GUARD
    if (mode->current == STATE_GAMEPLAY) {return;}

    mode->previous = mode->current;
    mode->current = STATE_GAMEPLAY;
}