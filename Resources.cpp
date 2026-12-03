#include "Game.h"
#include <stdexcept>
#include <iostream>

void CheckRequiredFiles() {                                              // pārbauda obligātos attēlus PIRMS loga atvēršanas
    const char* required[] = {
        "hokejists.png", "varti.png",
        "asvhokejists.png", "vacija.png",
        "karogs_asv.png", "karogs_vacija.png"
    };
    for (const char* file : required) {
        if (!FileExists(file)) {                                         // ja kaut viens fails trūkst
            throw runtime_error(
                string("Trukst obligatais fails: ") + file +
                "! Parbaudi, vai visi 6 png faili ir blakus programmai."
            );
        }
    }
}

void LoadImages() {                                                      // ielādē attēlus
    playerImg = LoadTexture("hokejists.png");
    goalImg = LoadTexture("varti.png");
    opponentImg[0] = LoadTexture("asvhokejists.png");
    opponentImg[1] = LoadTexture("vacija.png");
    flagImg[0] = LoadTexture("karogs_asv.png");
    flagImg[1] = LoadTexture("karogs_vacija.png");

    bool ok = playerImg.id != 0 && goalImg.id != 0;                      // id = 0 nozīmē, ka fails ir bojāts
    for (int i = 0; i < 2; i++) {
        if (opponentImg[i].id == 0 || flagImg[i].id == 0) ok = false;
    }
    if (!ok) {
        throw runtime_error("Neizdevas ieladet attelus! Parbaudi, vai visi 6 png faili nav bojati.");
    }
}

void LoadMyFont() {                                                      // burtveids ar latviešu burtiem
    int codepoints[256];
    int count = 0;
    for (int c = 32; c < 127; c++) codepoints[count++] = c;
    for (int c : LATVIAN) codepoints[count++] = c;

    font = LoadFontEx("C:/Windows/Fonts/arial.ttf", 60, codepoints, count);
    SetTextureFilter(font.texture, TEXTURE_FILTER_BILINEAR);
}

void LoadMyMusic() {                                                     // mūzika nav obligāta
    if (!IsAudioDeviceReady()) {
        musicStatus = "Nav skaņas ierīces";
        return;
    }
    musicStatus = "Mūzikas fails nav atrasts";
    const char* files[] = { "music.mp3", "music.ogg", "music.wav" };
    for (const char* file : files) {
        if (!FileExists(file)) continue;
        music = LoadMusicStream(file);
        if (music.frameCount > 0) {
            SetMusicVolume(music, MUSIC_VOLUME);
            PlayMusicStream(music);
            musicLoaded = true;
        } else {
            musicStatus = "Mūzikas failu neizdevās ielādēt";
        }
        break;
    }
}

void LoadMySounds() {                                                    // skaņas efekti nav obligāti
    if (!IsAudioDeviceReady()) return;
    if (!FileExists("hit.wav") || !FileExists("win.wav")) {
        cerr << "Bridinajums: skanas efekti (hit.wav vai win.wav) nav atrasti, spele turpinas bez tiem." << endl;
        return;
    }
    hitSound = LoadSound("hit.wav");
    winSound = LoadSound("win.wav");
    SetSoundVolume(hitSound, SFX_VOLUME);
    SetSoundVolume(winSound, SFX_VOLUME);
    soundsLoaded = true;
}