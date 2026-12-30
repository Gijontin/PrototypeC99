#include "project.h"
#include "UI.h"

//Run emcc in your project folder pointing to /c/raylib/raylib/src/libraylib.web.a
#if defined(PLATFORM_WEB) //some weird pre-setup for emscripten - it's suppose to compile the game into some web html (webassembly) shit that can be put onto a webpage with JS...
    #include <emscripten/emscripten.h>
#endif

static World world = {0};
static bool debugIsOn = false;

//prototype declaration of web-game-loop(while) version
void WholeAssProgramLoop(void);

int main(void){
    //debug prototype-calls
    void debug_displayFPS();
    void debug_displayPlayerPosition(const World *world, Entity player, Vector2 position, int fontsize);
    void debug_displayHighestEntityID(const World *world, Vector2 position, int fontsize);
    void debug_CollisionBoxes(World *world);

//INIT APP WINDOW (MUST BE FIRST)
    //1280x720, kinda baseline 720p resolution, but can easily scale to 1080, 1440, and 4K by multiplying with 1.5x, 2x, or 3x (respectively)
    InitWindow(SCREENWIDTH, SCREENHEIGHT, "PrototypeC99");
    SetRandomSeed((unsigned int)time(NULL)); //needs to be AFTER InitWindow - it's for Raylib's built-in number randomizer...

//INITS
    textures_Init();
    audio_Init();

    //demo, UI elements
    ui_InitUI(); //colour palettes init'd here
    textures_proceduralGeneration(pp_Current);

    //demo, world and player starts
    //World world = {0};
    world_Init(&world);
    world_InitGroundFloor(&world);
    player_Init(&world, &player, world_TileInputToPosition(MAX_COLS * 0.5, MAX_ROWS * 0.5));
    
    //bool debugIsOn = false;

    //demo, actually build the walls that make up a world's(map's) "arena"
    entity_buildWalls(&world);

#if defined(PLATFORM_WEB)
    // 0 = låt webbläsaren styra FPS (med requestAnimationFrame), 1 = simulera en oändlig loop
    emscripten_set_main_loop(WholeAssProgramLoop, 0, 1);
#else
    SetTargetFPS(60);
    while (!WindowShouldClose()){

    //UPDATERS INDEPENDANT OF GAME STATE
        //Cursor Update (omnipotentially exists beyond the state of the game, all hail da cursor!!!)
        cursor_Update(&cursorPosition);
        //Pixel Delta Time calc, normalized even further to Pixels Per Second (experimenting)
            float deltaTime = GetFrameTime() * 60.0f;
        //Regular Delta Time
            float dt = GetFrameTime();

        //palette-swap
            if (IsKeyPressed(KEY_RIGHT)){
                ui_cycleThemeIndex();
                textures_RebakeRenderPalette(pp_Current);
            }    

    //GAME STATE MACHINE
        switch (Game.current){
            case STATE_MENU: {
                //newGameState(&Game, STATE_GAMEPLAY);
                BeginDrawing();
                    ClearBackground(pp_Current->window_bg);
                    ui_UpdateUI(&btn_start, &cursorPosition);
                    btn_FiveLayering(btn_start, pp_Current);
                EndDrawing();
            } 
            break;
            case STATE_GAMEPLAY: {
            //Toggle Debug
                if (IsKeyPressed(KEY_B)){
                    debugIsOn = !debugIsOn;
                }
                
            //Updaters (render update system has to be called within BeginDrawing(), further down than the other updaters...)

            //MANUAL SPAWN TESTING
                if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                    entity_shootProjectile(&world, world.transforms[player].position, cursorPosition);
                    
                    //entity_createHeart(&world, world_SnapPosToTile(cursorPosition));
                }
                if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
                    // entity_Potion(&world, world_SnapPosToTile(cursorPosition));
                    entity_createEnemy(&world, world_SnapPosToTile(cursorPosition));
                }


                //spawntimers
                entity_FunctionTimer(entity_createBIGCHEESE, &world, world_TileInputToPosition(GetRandomValue(1, MAX_COLS), GetRandomValue(1, MAX_ROWS)), &spawnTimer_cheese, dt);
                entity_FunctionTimer(entity_createDaBomb, &world, world_TileInputToPosition(GetRandomValue(1, MAX_COLS), GetRandomValue(1, MAX_ROWS)), &spawnTimer_dabomb, dt);
                entity_FunctionTimer(entity_Potion, &world, world_TileInputToPosition(GetRandomValue(1, MAX_COLS), GetRandomValue(1, MAX_ROWS)), &spawnTimer_playerboost, dt);
        
                //system updaters
                lifeDurationSystem_Update(&world);
                speedBuffSystem_Update(&world);
                inputSystem_Update(&world);
                AISystem_Update(&world);
                activation_Updater(&world); //important to put after inputSystem
                movementSystem_Update(&world, deltaTime);
                collisionSystem_Update(&world);
                resolveSystem_Update(&world);

                //ALWAYS LAST IN LINE (AS THE FINAL UPDATER)
                world_ClearDeadEntities_Update(&world);


                BeginDrawing();

                    ClearBackground(pp_Current->window_bg);

                //Main Renderer
                    renderSystem_Draw(&PG_canvas.texture, &world, pp_Current);

                //Debug or Dev tooling rendering (keep after Main Renderer to act as overlay)
                if (debugIsOn) {
                    cursor_Debug();
                    world_Debug(&world, debugIsOn);
                    debug_displayFPS();
                    debug_displayPlayerPosition(&world, player, (Vector2){5.0f, 20.0f * 2}, 20);
                    debug_displayHighestEntityID(&world, (Vector2){5.0f, 20.0f * 3}, 20);
                    debug_CollisionBoxes(&world);
                    debug_AI(&world);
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
#endif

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
void debug_CollisionBoxes(World *world) {
    for (int i = 0; i < world->entityHighWaterCount; i++) {
        if ((world->masks[i] & COMP_COLLIDER) != COMP_COLLIDER) {continue;}

        DrawRectangleLinesEx((Rectangle){ 
                                world->colliders[i].collisionBox.x, 
                                world->colliders[i].collisionBox.y - world->colliders[i].collisionBox.height, 
                                world->colliders[i].collisionBox.width, 
                                world->colliders[i].collisionBox.height 
                            },
                            2.0f,
                            YELLOW);

    }
}



//Copy-paste the while-window-is-NOT-closed loop into this function to easier just compile the WEBASSEMBLY version without having a massive extra identical block
//(could use this within the regular desktop-app while loop as well but I don't want to...)
void WholeAssProgramLoop(void) {

//UPDATERS INDEPENDANT OF GAME STATE

    //Cursor Update (omnipotentially exists beyond the state of the game, all hail da cursor!!!)
    cursor_Update(&cursorPosition);

    //Pixel Delta Time calc, normalized even further to Pixels Per Second (experimenting)
        float deltaTime = GetFrameTime() * 60.0f;

    //Regular Delta Time
        float dt = GetFrameTime();

    //palette-swap
        if (IsKeyPressed(KEY_RIGHT)){
            ui_cycleThemeIndex();
            textures_RebakeRenderPalette(pp_Current);
        }    

//GAME STATE MACHINE
    switch (Game.current){
        case STATE_MENU: {
            //newGameState(&Game, STATE_GAMEPLAY);
            BeginDrawing();
                ClearBackground(pp_Current->window_bg);
                ui_UpdateUI(&btn_start, &cursorPosition);
                btn_FiveLayering(btn_start, pp_Current);
            EndDrawing();
        } 
        break;
        case STATE_GAMEPLAY: {
        //Toggle Debug
            if (IsKeyPressed(KEY_B)){
                debugIsOn = !debugIsOn;
            }
            
        //Updaters (render update system has to be called within BeginDrawing(), further down than the other updaters...)

        //MANUAL SPAWN TESTING
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                entity_shootProjectile(&world, world.transforms[player].position, cursorPosition);
                //entity_createHeart(&world, world_SnapPosToTile(cursorPosition));
            }
            if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
                entity_Potion(&world, world_SnapPosToTile(cursorPosition));
            }


            //spawntimers
            entity_FunctionTimer(entity_createBIGCHEESE, &world, world_TileInputToPosition(GetRandomValue(1, MAX_COLS), GetRandomValue(1, MAX_ROWS)), &spawnTimer_cheese, dt);
            entity_FunctionTimer(entity_createDaBomb, &world, world_TileInputToPosition(GetRandomValue(1, MAX_COLS), GetRandomValue(1, MAX_ROWS)), &spawnTimer_dabomb, dt);
            entity_FunctionTimer(entity_Potion, &world, world_TileInputToPosition(GetRandomValue(1, MAX_COLS), GetRandomValue(1, MAX_ROWS)), &spawnTimer_playerboost, dt);
    
            //system updaters
            lifeDurationSystem_Update(&world);
            speedBuffSystem_Update(&world);
            inputSystem_Update(&world);
            activation_Updater(&world); //important to put after inputSystem
            movementSystem_Update(&world, deltaTime);
            collisionSystem_Update(&world);
            resolveSystem_Update(&world);

            //ALWAYS LAST IN LINE (AS THE FINAL UPDATER)
            world_ClearDeadEntities_Update(&world);


            BeginDrawing();

                ClearBackground(pp_Current->window_bg);

            //Main Renderer
                renderSystem_Draw(&PG_canvas.texture, &world, pp_Current);

            //Debug or Dev tooling rendering (keep after Main Renderer to act as overlay)
            if (debugIsOn) {
                cursor_Debug();
                world_Debug(&world, debugIsOn);
                debug_displayFPS();
                debug_displayPlayerPosition(&world, player, (Vector2){5.0f, 20.0f * 2}, 20);
                debug_displayHighestEntityID(&world, (Vector2){5.0f, 20.0f * 3}, 20);
                debug_CollisionBoxes(&world);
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

