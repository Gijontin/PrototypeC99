#ifndef GAMESTATE_H
#define GAMESTATE_H

typedef enum {
    STATE_NONE,
    STATE_MENU,
    STATE_GAMEPLAY,
    STATE_GAMEOVER,
} GameState;

typedef struct {
    GameState current;
    GameState previous;
} GameStateStatus;

static inline void newGameState(GameStateStatus *gts, GameState newState){
    //GUARD
    if (gts->current == newState) {return;}

    gts->previous = gts->current;
    gts->current = newState;
}

#endif