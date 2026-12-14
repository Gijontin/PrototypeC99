#ifndef UI_H
#define UI_H

#include <stdio.h> //need dat spicy 'NULL', bruv
#include <string.h>
#include "raylib.h"
#include "project.h"

typedef enum {
    BTN_NONE,
    BTN_HOVER,
    BTN_CLICK,
    BTN_PRESS
} buttonState;

typedef enum {
    THEME_EMPTY,
    THEME_TOXIC,
    THEME_WOODS,
    THEME_ASHLANDS,
    THEME_PARCHMENT,
    THEME_DESERT,
    THEME_ICE,
} PP_THEME_ID;

typedef struct ProgramPalette {
    Color window_bg;
    Color control_bg;
    Color field_bg;
    Color highlight;
    Color midlight; //hover "highlight"
    Color shadow;
    Color darkshadow;
    Color text;
} ProgramPalette; //naming rule, short 'em as: pp_app | pp_battlescreen | pp_shopmenu | pp_evilplace, etc etc...

typedef struct {
    Rectangle recBox; //makes writing collision logic easier
    const char *text;
    buttonState state;
    void (*callback)(void *dataInput);
    int fontSize;
    //future improvements and/or changes:
    //String slice / view (struct { const char *data; size_t len; } //look into this in the future for more dynamically changing text
    //Vector2 position; //recBox is in charge of handling position as well ...at least for now
    //Vector2 size; //recBox handles size as well...
    //ProgramPallete *palette; //implement in the future IF I want to do palette override for specific buttons
} Button;
//String interning / ID handle (uint32_t label_id or enum) //could be more memory efficient way of handling recurring button text

//HELPER FUNCTION TO CREATE BUTTONS THAT ARE ALREADY ADJUST FOR BOTTOM-LEFT POSITION LOGIC
static inline Button ui_createButton(float x, float y, float w, float h, const char *text, void (*callback)(void *)){
    return (Button){
        .recBox = {x, y - h, w, h},
        .state = BTN_NONE,
        .callback = callback,
        .text = text,
        .fontSize = 20,
    };
}

//various pallettes:
extern const ProgramPalette *pp_Current;
extern const ProgramPalette pp_toxicmarsh;
extern const ProgramPalette pp_button;
extern const ProgramPalette pp_woods;
extern const ProgramPalette pp_ashlands;
extern const ProgramPalette pp_parchment;
extern const ProgramPalette pp_desert;
extern const ProgramPalette pp_ice;

extern Button btn_start;

void ui_InitUI();
void ui_UpdateUI(Button *btn,/*array of all the ui elements to check,*/const Vector2 *cursorpos);
void ui_cycleThemeIndex();
void ui_RenderUI(Button btn,/*array of all the ui elements to check,*/const ProgramPalette *pal);
void btn_FiveLayering(Button btn, const ProgramPalette *pal);

#endif