#include "Game.h"
#include <cstdlib>

DifficultyInfo GetInfo(Difficulty d) {      // atgriez datus pec grutibas
    switch (d) {
        case Difficulty::Easy:   return { "Viegli", 3, 5.0f, false, 0.0f };   // viegli: 3 stav
        case Difficulty::Medium: return { "Vidēji", 5, 4.0f, true, 1.2f };     // videji: 5 lenaki kustas
        default:                 return { "Grūti", 6, 4.0f, true, 2.5f };      // gruti: 6 atri kustas
    }
}

// paligfunkcijas
int RandInt(int a, int b) {                 // random veselais skaitlis no a lidz b
    return a + rand() % (b - a + 1);
}

float RandFloat(float a, float b) {         // random decimalskaitlis no a lidz b
    return a + (b - a) * (rand() / (float)RAND_MAX);
}

Rectangle Inflate(Rectangle r, float w, float h) {   // palielina taisnsturi uz visam pusem
    return { r.x - w / 2, r.y - h / 2, r.width + w, r.height + h };
}

template <typename T>                       // sablons - der int, float, double...
T ClampValue(T value, T low, T high) {      // ieliek skaitli robezas no low lidz high
    if (value < low) return low;            // ja par mazu, atgriez mazako
    if (value > high) return high;          // ja par lielu, atgriez lielako
    return value;                           // citadi atstaj ka bija
}

bool IsLetter(int c) {                      // vai simbols ir burts (latviesu burti ieskaitot)
    if (c >= 'a' && c <= 'z') return true;  // mazie burti
    if (c >= 'A' && c <= 'Z') return true;  // lielie burti
    for (int l : LATVIAN) {                 // latviesu burti
        if (c == l) return true;
    }
    return false;                           // viss pārējais nav burts
}

int CountChars(const string& text) {        // cik burtu vardā (UTF-8 burts var but vairakos baitos)
    int n = 0;
    for (unsigned char b : text) {
        if ((b & 0xC0) != 0x80) n++;        // skaitam tikai pirmos baitus
    }
    return n;
}
