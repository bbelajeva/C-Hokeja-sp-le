#include "Game.h"

void DrawScaled(Texture2D tex, float x, float y, float w, float h) {     // uzzime attelu izmera w x h
    Rectangle src = { 0, 0, (float)tex.width, (float)tex.height };       // viss attels
    Rectangle dst = { x, y, w, h };                                      // kur un cik liels
    DrawTexturePro(tex, src, dst, { 0, 0 }, 0.0f, WHITE);                // uzzime
}

void DrawFlag(Texture2D tex, float cx, float y, float h) {               // uzzime karogu ar saglabatam proporcijam
    float w = h * tex.width / tex.height;                                // aprekina platumu
    DrawScaled(tex, cx - w / 2, y, w, h);                                // centre pec cx
}

void DrawTextCentered(const char* text, float cx, float y, float size, Color color) {   // teksts centrets
    Vector2 m = MeasureTextEx(font, text, size, 1);                      // izmeram teksta platumu
    DrawTextEx(font, text, { cx - m.x / 2, y }, size, 1, color);         // zimejam
}

void DrawButton(Rectangle r, const char* label) {                        // uzzime sarkanu pogu ar tekstu
    bool hover = CheckCollisionPointRec(GetMousePosition(), r);          // vai pele ir virs pogas
    DrawRectangleRounded(r, 0.4f, 16, hover ? RED_HOV : RED_C);          // poga (gaisaka, ja pele virs)
    Vector2 m = MeasureTextEx(font, label, 36, 1);                       // teksta izmers
    DrawTextEx(font, label, { r.x + (r.width - m.x) / 2, r.y + (r.height - m.y) / 2 }, 36, 1, WHITE_C);   // teksts pogas vidu
}

bool Clicked(Rectangle r) {                                              // vai uzklikskinats uz taisnsturi
    return CheckCollisionPointRec(GetMousePosition(), r) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

// pogu vietas
Rectangle MenuButton(int i) {                                            // grutibas pogas
    return { (WIDTH - 300) / 2.0f, 265.0f + i * 65.0f, 300, 55 };
}

Rectangle TeamCard(int i) {                                              // valstu kartites ar karogiem
    return { 250.0f + i * 160.0f, 120.0f, 140, 100 };
}

Rectangle RetryButton() { return { 150, 350, 240, 80 }; }                // poga "Atkartot"
Rectangle MenuBackButton() { return { 410, 350, 240, 80 }; }             // poga "Izvelne"
