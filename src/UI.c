#include "UI.h"
#include "cursor.h"

const ProgramPalette pp_base = {
    .window_bg  = (Color){ 0x39, 0x40, 0x53, 0xFF }, // #394053 - Main screen / window canvas
    .control_bg = (Color){ 0x6E, 0x63, 0x62, 0xFF }, // #6E6362 - Button & panel face
    .field_bg   = (Color){ 0x4E, 0x4A, 0x59, 0xFF }, // #4E4A59 - Recessed boxes / containers
    .highlight  = (Color){ 0x7C, 0xAE, 0x7A, 0xFF }, // #7CAE7A - Outer top-left bevel edge
    .midlight   = (Color){ 0x83, 0x90, 0x73, 0xFF }, // #839073 - Inner top-left bevel & hover state
    .shadow     = (Color){ 0x4E, 0x4A, 0x59, 0xFF }, // #4E4A59 - Inner bottom-right bevel
    .darkshadow = (Color){ 0x39, 0x40, 0x53, 0xFF }, // #394053 - Outer bottom-right cast shadow
    .text       = (Color){ 0x7C, 0xAE, 0x7A, 0xFF }, // #7CAE7A - Primary labels & UI text
};
// Button-tuned 5-color ramp: #1C1F26 -> #2E333D -> #4A5160 -> #6B7487 -> #9BA5B8 (plus #E6EAF2 text)
const ProgramPalette pp_button = {
    .window_bg  = (Color){ 0x2E, 0x33, 0x3D, 0xFF }, // #2E333D - Main screen / window canvas
    .control_bg = (Color){ 0x4A, 0x51, 0x60, 0xFF }, // #4A5160 - Button & panel face (true midtone)
    .field_bg   = (Color){ 0x2E, 0x33, 0x3D, 0xFF }, // #2E333D - Recessed boxes / containers
    .highlight  = (Color){ 0x9B, 0xA5, 0xB8, 0xFF }, // #9BA5B8 - Outer top-left bevel edge (brightest)
    .midlight   = (Color){ 0x6B, 0x74, 0x87, 0xFF }, // #6B7487 - Inner top-left bevel & hover state
    .shadow     = (Color){ 0x2E, 0x33, 0x3D, 0xFF }, // #2E333D - Inner bottom-right bevel
    .darkshadow = (Color){ 0x1C, 0x1F, 0x26, 0xFF }, // #1C1F26 - Outer bottom-right cast shadow (darkest)
    .text       = (Color){ 0xE6, 0xEA, 0xF2, 0xFF }, // #E6EAF2 - High-contrast label text
};

Button *btn_array;
Button btn_start;

void ui_InitUI(){
    btn_start = ui_createButton((SCREENWIDTH * 0.5f) - TILESIZE, SCREENHEIGHT * 0.5f, TILESIZE * 2, TILESIZE, "Start", setStateToGame);
}

void ui_UpdateUI(Button *btn,/*array of all the ui elements to check,*/const Vector2 *cursorpos){
    
    //Redundant, already fixed with a compound literal init helper function
    // Rectangle adjustbox = btn->recBox;
    // adjustbox.y = (btn->recBox.y - btn->recBox.height);

    if (CheckCollisionPointRec(*cursorpos, btn->recBox)) {
        btn->state = BTN_HOVER;
        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
            btn->state = BTN_PRESS;
        }
        if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
            //GUARD
            if (btn->callback != NULL) {
                btn->callback(&Game);
            }
        }
    } else {
        btn->state = BTN_NONE;
    }
}

void ui_RenderUI(Button btn,/*array of all the ui elements to check,*/const ProgramPalette *pal){
    
    //future template when an array is in the game
    for (int i = 0; i < 1; i++) {}

    btn_FiveLayering(btn, pal);
}

void btn_FiveLayering(Button btn, const ProgramPalette *pal){

    Color ds  = pal->darkshadow;
    Color s   = pal->shadow;
    Color hl  = pal->highlight;
    Color ml  = pal->midlight;
    Color cbg = pal->control_bg;
    Color txt = pal->text;

    switch (btn.state)
    {
    case BTN_NONE: {
        //change nothing...
    }
    break;
    case BTN_HOVER: {
        cbg = pal->midlight; //just brighten center
    }
    break;
    case BTN_CLICK: {

    }
    break;
    case BTN_PRESS: {
        // Invert bevel ramp (raised -> sunken) + darken face slightly
        ds  = pal->highlight;
        hl  = pal->darkshadow;
        s   = pal->midlight;
        ml  = pal->shadow;
        cbg = pal->shadow;
        txt = pal->darkshadow;
    }
    break;
    
    default:
        break;
    }
    //Går efter classic W98 stil så typ 5 rektanglar eller nått:
    //L1, BR-shadow
    DrawRectangle(btn.recBox.x, btn.recBox.y, btn.recBox.width, btn.recBox.height, ds);
    //L2, TL-highlight
    DrawRectangle(btn.recBox.x + 2, btn.recBox.y, btn.recBox.width - 2, btn.recBox.height - 2, hl);
    //L3, BR-background
    DrawRectangle(btn.recBox.x + 2, btn.recBox.y + 2, btn.recBox.width - 3, btn.recBox.height - 3, s);
    //L4, TP-background
    DrawRectangle(btn.recBox.x + 2, btn.recBox.y + 2, btn.recBox.width - 4, btn.recBox.height - 4, ml);
    //L5 Center-background (for the text)
    DrawRectangle(btn.recBox.x + 3, btn.recBox.y + 3, btn.recBox.width - 5, btn.recBox.height - 5, cbg);

    int textWidth = MeasureText(btn.text, btn.fontSize);
    DrawText(btn.text,
        btn.recBox.x + (btn.recBox.width - textWidth) * 0.5f,
        btn.recBox.y + (btn.recBox.height - btn.fontSize) * 0.5f,
        btn.fontSize,
        txt);
}