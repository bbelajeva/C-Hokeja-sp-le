#include "Game.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <exception>

int main(int argc, char* argv[]) {
    try {                                                                // vispirms parbaudam argumentus (pirms loga)
        ReadArguments(argc, argv);
    }
    catch (const exception& e) {                                         // ja argumenti nepareizi
        cerr << "Kluda: " << e.what() << endl;                           // izvadam kludas ziņojumu
        cerr << "Pareiza lietosana: Hokejists.exe [easy|medium|hard] [usa|germany]" << endl;
        return 1;                                                        // beidzam programmu ar kludas kodu
    }

    srand((unsigned)time(nullptr));                                      // random katru reizi cits
    InitWindow(WIDTH, HEIGHT, "Hokejists - Sasniedz Vartus!");           // izveido logu
    InitAudioDevice();                                                   // iesledz skanu
    SetTargetFPS(FPS);                                                   // 60 kadri sekunde
    SetExitKey(KEY_NULL);                                                // lai ESC neaizver programmu

    LoadBestTimes();                                                     // nolasa labakos laikus no faila

    try {                                                                // kludu kontrole
        LoadMyFont();                                                    // burtveids
        LoadImages();                                                    // attēli (var izmest izņēmumu)
        LoadMyMusic();                                                   // muzika
        LoadMySounds();                                                  // skanas efekti

        while (!WindowShouldClose() && !quitGame) {                      // galvenais cikls
            if (musicLoaded) {
                UpdateMusicStream(music);                                // muzikai jaatjauno katru kadru
                if (IsKeyPressed(KEY_M) && state != State::NameEntry) {  // M = muzika on/off (ne tad, kad raksta vardu)
                    musicOn = !musicOn;
                    SetMusicVolume(music, musicOn ? MUSIC_VOLUME : 0.0f);
                }
            }

            if (state == State::NameEntry) UpdateNameEntry();            // varda ievades loģika
            else if (state == State::Menu) UpdateMenu();                 // izvelnes loģika
            else UpdateGame();                                           // speles loģika

            BeginDrawing();                                              // sakam zimet
            ClearBackground(ICE_C);                                      // ledus fons
            if (state == State::NameEntry) DrawNameEntry();              // zimejam varda ievadi
            else if (state == State::Menu) DrawMenu();                   // zimejam izvelni
            else DrawGame();                                             // vai speli
            EndDrawing();                                                // beidzam zimet
        }
    }
    catch (const exception& e) {                                         // ja bija kluda (piem. nav attela)
        cerr << "Kluda: " << e.what() << endl;                           // izvadam kludu terminali
    }

    if (musicLoaded) UnloadMusicStream(music);                           // atbrivojam muziku
    if (soundsLoaded) {                                                  // atbrivojam skanas efektus
        UnloadSound(hitSound);
        UnloadSound(winSound);
    }
    UnloadFont(font);                                                    // atbrivojam burtveidu
    UnloadTexture(playerImg);                                            // atbrivojam attelus
    UnloadTexture(goalImg);
    for (int i = 0; i < 2; i++) {
        UnloadTexture(opponentImg[i]);
        UnloadTexture(flagImg[i]);
    }
    CloseAudioDevice();                                                  // aizver skanu
    CloseWindow();                                                       // aizver logu
    return 0;
}
