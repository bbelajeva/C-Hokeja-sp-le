#include "Game.h"
#include <stdexcept>

void LoadImages() {                                                      // ielade attelus (var izmest izņēmumu)
    playerImg = LoadTexture("hokejists.png");
    goalImg = LoadTexture("varti.png");
    opponentImg[0] = LoadTexture("asvhokejists.png");
    opponentImg[1] = LoadTexture("vacija.png");
    flagImg[0] = LoadTexture("karogs_asv.png");
    flagImg[1] = LoadTexture("karogs_vacija.png");

    bool ok = playerImg.id != 0 && goalImg.id != 0;                      // id = 0 nozime, ka neizdevas ieladet
    for (int i = 0; i < 2; i++) {
        if (opponentImg[i].id == 0 || flagImg[i].id == 0) ok = false;
    }
    if (!ok) {                                                           // ja kads attels trukst
        throw runtime_error("Neizdevas ieladet attelus! Parbaudi, vai visi 6 png faili ir blakus programmai.");
    }
}

void LoadMyFont() {                                                      // burtveids ar latviesu burtiem
    int codepoints[256];                                                 // burtu kodi, ko ieladesim
    int count = 0;
    for (int c = 32; c < 127; c++) codepoints[count++] = c;              // parastie burti un cipari
    for (int c : LATVIAN) codepoints[count++] = c;                       // pievienojam latviesu burtus

    font = LoadFontEx("C:/Windows/Fonts/arial.ttf", 60, codepoints, count);   // ladejam Arial
    SetTextureFilter(font.texture, TEXTURE_FILTER_BILINEAR);             // gludaks teksts
}

void LoadMyMusic() {                                                     // muzika nav obligata
    if (!IsAudioDeviceReady()) {                                         // ja nav skanas iekartas
        musicStatus = "Nav skaņas ierīces";
        return;
    }
    musicStatus = "Mūzikas fails nav atrasts";                           // pieņemam, ka faila nav
    const char* files[] = { "music.mp3", "music.ogg", "music.wav" };     // ko meklesim
    for (const char* file : files) {
        if (!FileExists(file)) continue;                                 // ja nav faila, meklejam talak
        music = LoadMusicStream(file);                                   // ladejam muzikas failu
        if (music.frameCount > 0) {                                      // ja izdevas
            SetMusicVolume(music, MUSIC_VOLUME);                         // uzliekam skalumu
            PlayMusicStream(music);                                      // sakam skanet
            musicLoaded = true;
        } else {
            musicStatus = "Mūzikas failu neizdevās ielādēt";
        }
        break;                                                           // pietiek ar pirmo atrasto
    }
}

void LoadMySounds() {                                                    // skanas efekti nav obligati
    if (!IsAudioDeviceReady()) return;                                   // ja nav skanas iekartas, neko nedaram
    if (!FileExists("hit.wav") || !FileExists("win.wav")) return;        // ja failu nav, spele darbojas bez efektiem
    hitSound = LoadSound("hit.wav");                                     // ladejam trapijuma skanu
    winSound = LoadSound("win.wav");                                     // ladejam uzvaras skanu
    SetSoundVolume(hitSound, SFX_VOLUME);                                // uzliekam skalumu
    SetSoundVolume(winSound, SFX_VOLUME);
    soundsLoaded = true;                                                 // atzimejam, ka viss ieladets
}
