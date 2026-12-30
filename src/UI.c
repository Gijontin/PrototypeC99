#include "UI.h"
#include "cursor.h"

const ProgramPalette *pp_Current;

const ProgramPalette pp_toxicmarsh = {
    // --- Deep slate base & shadows (darkest) ---
    .darkshadow = (Color){ 0x39, 0x40, 0x53, 0xFF }, // #394053 - Outer bottom-right cast shadow
    .window_bg  = (Color){ 0x39, 0x40, 0x53, 0xFF }, // #394053 - Main screen / window canvas
    .field_bg   = (Color){ 0x4E, 0x4A, 0x59, 0xFF }, // #4E4A59 - Recessed boxes / containers
    .shadow     = (Color){ 0x4E, 0x4A, 0x59, 0xFF }, // #4E4A59 - Inner bottom-right bevel
    // --- Midtone bridge ---
    .control_bg = (Color){ 0x6E, 0x63, 0x62, 0xFF }, // #6E6362 - Button & panel face
    // --- Sage highlights & foreground (brightest) ---
    .midlight   = (Color){ 0x83, 0x90, 0x73, 0xFF }, // #839073 - Inner top-left bevel & hover state
    .highlight  = (Color){ 0x7C, 0xAE, 0x7A, 0xFF }, // #7CAE7A - Outer top-left bevel edge
    .text       = (Color){ 0x7C, 0xAE, 0x7A, 0xFF }, // #7CAE7A - Primary labels & UI text
};
const ProgramPalette pp_woods = {
    // --- Brown side (top of XML: dark -> light) ---
    .darkshadow = (Color){ 0x58, 0x2F, 0x0E, 0xFF }, // #582F0E (Dark Walnut) - Outer bottom-right cast shadow
    .shadow     = (Color){ 0x7F, 0x4F, 0x24, 0xFF }, // #7F4F24 (Saddle Brown) - Inner bottom-right bevel
    .control_bg = (Color){ 0x93, 0x66, 0x39, 0xFF }, // #936639 (Toffee Brown) - Button & panel face
    .midlight   = (Color){ 0xA6, 0x8A, 0x64, 0xFF }, // #A68A64 (Camel) - Inner top-left bevel & hover state
    // --- Center peak (brightest meeting point) ---
    .highlight  = (Color){ 0xB6, 0xAD, 0x90, 0xFF }, // #B6AD90 (Khaki Beige) - Outer top-left bevel edge
    .text       = (Color){ 0xC2, 0xC5, 0xAA, 0xFF }, // #C2C5AA (Dry Sage - Light) - Primary labels & UI text
    // --- Green side (bottom of XML: light -> dark) ---
    .field_bg   = (Color){ 0x41, 0x48, 0x33, 0xFF }, // #414833 (Ebony) - Recessed boxes / containers
    .window_bg  = (Color){ 0x33, 0x3D, 0x29, 0xFF }, // #333D29 (Charcoal Brown) - Main screen / window canvas
};
const ProgramPalette pp_ashlands = {
    // --- Deep ash & charcoal shadows (darkest) ---
    .darkshadow = (Color){ 0x32, 0x31, 0x2D, 0xFF }, // #32312D (Graphite) - Outer bottom-right cast shadow
    .window_bg  = (Color){ 0x32, 0x31, 0x2D, 0xFF }, // #32312D (Graphite) - Main screen / window canvas
    .field_bg   = (Color){ 0x4D, 0x3C, 0x32, 0xFF }, // #4D3C32 (Taupe) - Recessed boxes / containers
    .shadow     = (Color){ 0x4D, 0x3C, 0x32, 0xFF }, // #4D3C32 (Taupe) - Inner bottom-right bevel
    // --- Midtone ash surface ---
    .control_bg = (Color){ 0x8C, 0x7E, 0x6C, 0xFF }, // #8C7E6C (Dusty Taupe) - Button & panel face
    // --- Pale silver highlights & foreground (brightest) ---
    .midlight   = (Color){ 0xC2, 0xB9, 0xB0, 0xFF }, // #C2B9B0 (Silver - Warm) - Inner top-left bevel & hover state
    .highlight  = (Color){ 0xC6, 0xC5, 0xC3, 0xFF }, // #C6C5C3 (Silver - Cool) - Outer top-left bevel edge
    .text       = (Color){ 0xC6, 0xC5, 0xC3, 0xFF }, // #C6C5C3 (Silver - Cool) - Primary labels & UI text
};
const ProgramPalette pp_parchment = {
    // --- Bright parchment surfaces & highlights (lightest) ---
    .highlight  = (Color){ 0xF8, 0xF4, 0xEF, 0xFF }, // #F8F4EF (Parchment) - Outer top-left bevel edge
    .field_bg   = (Color){ 0xF8, 0xF4, 0xEF, 0xFF }, // #F8F4EF (Parchment) - Recessed boxes / text fields
    .window_bg  = (Color){ 0xD8, 0xC3, 0xA5, 0xFF }, // #D8C3A5 (Pale Oak) - Main screen / window canvas
    .midlight   = (Color){ 0xD8, 0xC3, 0xA5, 0xFF }, // #D8C3A5 (Pale Oak) - Inner top-left bevel & hover state
    // --- Warm rose-taupe button surface ---
    .control_bg = (Color){ 0xC4, 0x9A, 0x9D, 0xFF }, // #C49A9D (Rosy Taupe) - Button & panel face
    // --- Deep wine & mocha shadows + dark ink text (darkest) ---
    .shadow     = (Color){ 0x71, 0x3B, 0x4A, 0xFF }, // #713B4A (Wine Plum) - Inner bottom-right bevel
    .darkshadow = (Color){ 0x35, 0x2B, 0x2A, 0xFF }, // #352B2A (Deep Mocha) - Outer bottom-right cast shadow
    .text       = (Color){ 0x35, 0x2B, 0x2A, 0xFF }, // #352B2A (Deep Mocha) - High-contrast ink text
};
const ProgramPalette pp_desert = {
    // --- Cool desert shadows & twilight base (darkest) ---
    .darkshadow = (Color){ 0x39, 0x4C, 0x64, 0xFF }, // #394C64 (Charcoal Blue) - Outer bottom-right cast shadow
    .window_bg  = (Color){ 0x39, 0x4C, 0x64, 0xFF }, // #394C64 (Charcoal Blue) - Main screen / window canvas
    .field_bg   = (Color){ 0x7B, 0x78, 0x85, 0xFF }, // #7B7885 (Rosy Granite) - Recessed boxes / containers
    .shadow     = (Color){ 0x7B, 0x78, 0x85, 0xFF }, // #7B7885 (Rosy Granite) - Inner bottom-right bevel
    // --- Sun-baked sandstone surface ---
    .control_bg = (Color){ 0xB7, 0xA6, 0x82, 0xFF }, // #B7A682 (Khaki Beige) - Button & panel face
    // --- Bright sand highlights & foreground (brightest) ---
    .midlight   = (Color){ 0xE7, 0xC9, 0x8B, 0xFF }, // #E7C98B (Apricot Cream) - Inner top-left bevel & hover state
    .highlight  = (Color){ 0xE7, 0xE6, 0xCE, 0xFF }, // #E7E6CE (Beige) - Outer top-left bevel edge
    .text       = (Color){ 0xE7, 0xE6, 0xCE, 0xFF }, // #E7E6CE (Beige) - Primary labels & UI text
};
const ProgramPalette pp_ice = {
    // --- Deep glacial shadows & base (darkest) ---
    .darkshadow = (Color){ 0x0E, 0x11, 0x16, 0xFF }, // #0E1116 (950) - Outer bottom-right cast shadow
    .window_bg  = (Color){ 0x13, 0x19, 0x20, 0xFF }, // #131920 (900) - Main screen / window canvas
    .field_bg   = (Color){ 0x27, 0x32, 0x3F, 0xFF }, // #27323F (800) - Recessed boxes / containers
    .shadow     = (Color){ 0x3A, 0x4B, 0x5F, 0xFF }, // #3A4B5F (700) - Inner bottom-right bevel

    // --- Midtone slate-ice surface ---
    .control_bg = (Color){ 0x4E, 0x64, 0x7E, 0xFF }, // #4E647E (600) - Button & panel face

    // --- Frost highlights & foreground (brightest) ---
    .midlight   = (Color){ 0x81, 0x97, 0xB1, 0xFF }, // #8197B1 (400) - Inner top-left bevel & hover state
    .highlight  = (Color){ 0xC0, 0xCB, 0xD8, 0xFF }, // #C0CBD8 (200) - Outer top-left bevel edge
    .text       = (Color){ 0xEF, 0xF2, 0xF5, 0xFF }, // #EFF2F5 (50)  - High-contrast frost text
};

const ProgramPalette *pp_Array[] = {
    &pp_toxicmarsh,
    &pp_woods,
    &pp_ashlands,
    &pp_parchment,
    &pp_desert,
    &pp_ice
};

const ProgramPalette pp_button = {
    // --- Deep base & shadows (darkest) ---
    .darkshadow = (Color){ 0x1C, 0x1F, 0x26, 0xFF }, // #1C1F26 - Outer bottom-right cast shadow (darkest)
    .window_bg  = (Color){ 0x2E, 0x33, 0x3D, 0xFF }, // #2E333D - Main screen / window canvas
    .field_bg   = (Color){ 0x2E, 0x33, 0x3D, 0xFF }, // #2E333D - Recessed boxes / containers
    .shadow     = (Color){ 0x2E, 0x33, 0x3D, 0xFF }, // #2E333D - Inner bottom-right bevel
    // --- Midtone surface & hover ---
    .control_bg = (Color){ 0x4A, 0x51, 0x60, 0xFF }, // #4A5160 - Button & panel face (true midtone)
    .midlight   = (Color){ 0x6B, 0x74, 0x87, 0xFF }, // #6B7487 - Inner top-left bevel & hover state
    // --- Highlights & foreground (brightest) ---
    .highlight  = (Color){ 0x9B, 0xA5, 0xB8, 0xFF }, // #9BA5B8 - Outer top-left bevel edge
    .text       = (Color){ 0xE6, 0xEA, 0xF2, 0xFF }, // #E6EAF2 - High-contrast label text (brightest)
};

Button *btn_array;
Button btn_start;

void ui_InitUI(){
    pp_Current = pp_Array[THEME_PARCHMENT];
    btn_start = ui_createButton((SCREENWIDTH * 0.5f) - TILESIZE, SCREENHEIGHT * 0.5f, SCREENWIDTH * 0.1f, SCREENHEIGHT * 0.1f, "Start", setStateToGame);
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
void ui_cycleThemeIndex(){
    static int currentIndex = 0;
    //GUARD
    if (pp_Array == NULL) {return;}
    
    int indexCount = sizeof(pp_Array) / sizeof(pp_Array[0]);

    if (IsKeyPressed(KEY_RIGHT)){
        //Modulus makes it automatically wrap around if exceeding indexCount...
        currentIndex = (currentIndex + 1) % indexCount;
        pp_Current = pp_Array[currentIndex];
    }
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