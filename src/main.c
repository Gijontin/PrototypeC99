#include "project.h"

//Run emcc in your project folder pointing to /c/raylib/raylib/src/libraylib.web.a
#if defined(PLATFORM_WEB) //some weird pre-setup for emscripten - it's suppose to compile the game into some web html shit that can be put onto a webpage with JS...
    #include <emscripten/emscripten.h>
#endif
/*
# 1. Load Emscripten into your current terminal session (skip if already active)
source /c/raylib/emsdk/emsdk_env.sh

# 2. Compile your C files and link libraylib.web.a
emcc *.c -o index.html -Os -Wall /c/raylib/raylib/src/libraylib.web.a -I/c/raylib/raylib/src -s USE_GLFW=3 -s ASYNCIFY -DPLATFORM_WEB

*/


int main(void){
    //debug prototype-calls
    void debug_displayFPS();
    void debug_displayPlayerPosition(const World *world, Entity player, Vector2 position, int fontsize);
    void debug_displayHighestEntityID(const World *world, Vector2 position, int fontsize);

    //1280x720, kinda baseline 720p resolution, but can easily scale to 1080, 1440, and 4K by multiplying with 1.5x, 2x, or 3x (respectively)
    InitWindow(SCREENWIDTH, SCREENHEIGHT, "PrototypeC99");
    SetTargetFPS(60);
    SetRandomSeed((unsigned int)time(NULL)); //needs to be AFTER InitWindow

//INITS
    textures_Init();
    audio_Init();
    GameStateStatus Game = {
        .current = STATE_MENU,
        .previous = STATE_NONE
    };

    World world = {0};
    world_Init(&world);
    player_Init(&world, &player, world_TileInputToPosition(MAX_COLS * 0.5, MAX_ROWS * 0.5));
    
    bool debugIsOn = false;

    float spawnTimer = 5.0f;
    float spawnTimer2 = 10.0f;

    entity_buildWalls(&world);

    while (!WindowShouldClose()){

    //GAME STATE MACHINE
        switch (Game.current){
            case STATE_MENU: {
                newGameState(&Game, STATE_GAMEPLAY);
                } 
            break;
            case STATE_GAMEPLAY: {
            //Toggle Debug
                if (IsKeyPressed(KEY_B)){
                    debugIsOn = !debugIsOn;
                }
            //Delta Time calc, normalized even further to Pixels Per Second
                float deltaTime = GetFrameTime() * 60.0f; 
                
            //Updaters
                spawnTimer += GetFrameTime();
                if (spawnTimer >= 5.0f) {
                    spawnTimer -= 5.0f;
                    entity_createBIGCHEESE(&world, world_TileInputToPosition(GetRandomValue(1, MAX_COLS), GetRandomValue(1, MAX_ROWS)));
                    entity_createDaBomb(&world, world_TileInputToPosition(GetRandomValue(1, MAX_COLS), GetRandomValue(1, MAX_ROWS)));
                }
                spawnTimer2 += GetFrameTime();
                if (spawnTimer2 >= 10.0f) {
                    spawnTimer2 -= 10.0f;
                    entity_playerBoost(&world, world_TileInputToPosition(GetRandomValue(1, MAX_COLS), GetRandomValue(1, MAX_ROWS)));
                }
                
                cursor_Update(&cursorPosition);

                if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                    //entity_createBIGCHEESE(&world, world_SnapPosToTile(cursorPosition));
                    entity_createProjectile(&world, world.transforms[player].position, cursorPosition);
                }
                if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
                    //entity_createWall(&world, world_SnapPosToTile(cursorPosition));
                    //entity_createDaBomb(&world, world_SnapPosToTile(cursorPosition));
                    entity_playerBoost(&world, world_SnapPosToTile(cursorPosition));
                }

                lifeDurationSystem_Update(&world);
                speedBuffSystem_Update(&world);
                inputSystem_Update(&world);
                movementSystem_Update(&world, deltaTime);
                collisionSystem_Update(&world);
                resolveSystem_Update(&world);

                //ALWAYS LAST IN LINE (AS THE FINAL UPDATER)
                world_ClearDeadEntities_Update(&world);


                BeginDrawing();

                    ClearBackground(BEIGE);

                //Main Renderer
                    renderSystem_Draw(&world);

                //Debug or Dev tooling rendering (keep after Main Renderer to act as overlay)
                if (debugIsOn) {
                    cursor_Debug();
                    world_Debug(&world, debugIsOn);
                    debug_displayFPS();
                    debug_displayPlayerPosition(&world, player, (Vector2){5.0f, 20.0f * 2}, 20);
                    debug_displayHighestEntityID(&world, (Vector2){5.0f, 20.0f * 3}, 20);
                }

                    world_displayScore(&world);
                    player_DebugShowHealth(&world, &player);

                EndDrawing();
                } 
            break;
            case STATE_GAMEOVER: {

                } 
            break;

            default:
                break;
        }
    }
    
    textures_DInit();
    audio_DeInit();
    CloseWindow();

    return 0;
}

void debug_displayFPS(){
    int fontsize = 25;
    int fps = GetFPS();
    const char *text = TextFormat("%dFPS", fps);
    int textWidth = MeasureText(text, fontsize);
    
    DrawText(text, GetScreenWidth() - textWidth - 10, 5, fontsize, BLACK);
}
void debug_displayPlayerPosition(const World *world, Entity player, Vector2 position, int fontsize) {
    const char *text = TextFormat("PlayerPosition: %1.fx, %1.fy", world->transforms[player].position.x, world->transforms[player].position.y);
    int textWidth = MeasureText(text, fontsize);
    
    DrawText(text, position.x, position.y, fontsize, BLACK);
}
void debug_displayHighestEntityID(const World *world, Vector2 position, int fontsize) {
    const char *text = TextFormat("Highest Entity ID: %d", world->entityHighWaterCount);
    int textWidth = MeasureText(text, fontsize);

    DrawText(text, position.x, position.y, fontsize, BLACK);
}