#include "Game.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <exception>

int main(int argc, char* argv[]) {
    SetTraceLogLevel(LOG_WARNING);                                       // <-- 1. ŠEIT (paslēpj garos raylib INFO tekstus)

    try {                                                                // vispirms pārbaudām argumentus un obligātos failus (pirms loga)
        ReadArguments(argc, argv);
        CheckRequiredFiles();                                            // <-- 2. ŠEIT (pārbauda 6 .png failus pirms loga atvēršanas)
    }
    catch (const exception& e) {                                         // ja argumenti nepareizi vai trūkst kāda attēla
        cerr << "Kluda: " << e.what() << endl;                           // izvada kļūdas ziņojumu
        cerr << "Pareiza lietosana: Hokejists.exe [easy|medium|hard] [usa|germany]" << endl;
        cerr << "Nospied Enter, lai aizvertu..." << endl;
        cin.get();                                                       // <-- 3. ŠEIT (gaida Enter, lai terminālis uzreiz neaizvērtos)
        return 1;                                                        // programma beidzas, logs nemaz neatveras
    }

    srand((unsigned)time(nullptr));                                      // tālāk viss pārējais kods paliek kā bija
    InitWindow(WIDTH, HEIGHT, "Hokejists - Sasniedz Vartus!");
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
