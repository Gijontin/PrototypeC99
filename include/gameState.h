#ifndef GAMESTATE_H
#define GAMESTATE_H

typedef enum {
    STATE_NONE,
    STATE_MENU,
    STATE_GAMEPLAY,
    STATE_GAMEOVER,
} GameStateStatus;

typedef struct {
    GameStateStatus current;
    GameStateStatus previous;
} GameState;

extern GameState Game;

static inline void newGameState(GameState *gts, GameStateStatus newState){
    //GUARD
    if (gts->current == newState) {return;}

    gts->previous = gts->current;
    gts->current = newState;
}

void setStateToGame(void *dataInput);

#endif