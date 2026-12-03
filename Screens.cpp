#include "Game.h"

void UpdateNameEntry() {
    if (IsKeyPressed(KEY_ESCAPE)) { quitGame = true; return; }           // ESC = iziet

    int c = GetCharPressed();                                            // nakamais ievaditais simbols (0, ja nav)
    while (c > 0) {                                                      // vienā kadrā var but vairaki
        if (c >= '0' && c <= '9') {                                      // ja ievadits cipars
            nameError = "Kļūda: vārds nedrīkst saturēt ciparus!";
        } else if (!IsLetter(c)) {                                       // ja nav burts (zimes, atstarpe...)
            nameError = "Kļūda: atļauti tikai burti!";
        } else if (CountChars(playerName) >= MAX_NAME_LENGTH) {          // ja vards jau par garu
            nameError = "Kļūda: vārds ir pārāk garš (max 12 burti)!";
        } else {                                                         // viss kartiba
            int size = 0;
            playerName += CodepointToUTF8(c, &size);                     // pievienojam burtu vardam
            nameError = "";                                              // kluda vairs nav
        }
        c = GetCharPressed();                                            // nakamais simbols
    }

    if (IsKeyPressed(KEY_BACKSPACE) && !playerName.empty()) {            // Backspace dzes pedejo burtu
        while (!playerName.empty()) {
            unsigned char last = playerName.back();                      // pedejais baits
            playerName.pop_back();                                       // nonemam to
            if ((last & 0xC0) != 0x80) break;                            // ja tas bija burta sakums, pietiek
        }
        nameError = "";
    }

    if (IsKeyPressed(KEY_ENTER)) {                                       // Enter = apstiprinat vardu
        if (playerName.empty()) {                                        // tuksu vardu nedrikst
            nameError = "Kļūda: ievadi savu vārdu!";
        } else if (autoStart) {                                          // ja grutiba bija doma ar argumentu
            autoStart = false;
            StartGame(startDifficulty);                                  // sakam speli uzreiz
        } else {
            state = State::Menu;                                         // citadi uz izvelni
        }
    }
}

void DrawNameEntry() {
    DrawScaled(playerImg, 90, 200, 120, 120);                            // musu hokejists pa kreisi
    DrawScaled(opponentImg[static_cast<int>(opponent)], 590, 200, 120, 120);   // pretinieks pa labi

    DrawTextCentered("HOKEJISTS", WIDTH / 2.0f, 15, 58, RED_C);          // virsraksts
    DrawTextCentered("Ievadi savu vārdu:", WIDTH / 2.0f, 130, 30, DARK_C);   // uzraksts

    Rectangle box = { 250, 180, 300, 60 };                               // ievades lauks
    DrawRectangleRounded(Inflate(box, 6, 6), 0.3f, 12, RED_C);           // sarkans ramis
    DrawRectangleRounded(box, 0.3f, 12, WHITE_C);                        // balts lauks

    const char* cursor = ((int)(GetTime() * 2) % 2 == 0) ? "|" : "";     // mirgojosa svitra
    DrawTextCentered((playerName + cursor).c_str(), WIDTH / 2.0f, 193, 36, DARK_C);   // vards laukā

    if (!nameError.empty()) {                                            // ja ir kluda, radam to
        DrawTextCentered(nameError.c_str(), WIDTH / 2.0f, 265, 24, RED_C);
    }

    DrawTextCentered("Enter: turpināt   ESC: iziet   (tikai burti, max 12)", WIDTH / 2.0f, 468, 20, DARK_C);   // padomi
}

// izvelne
void UpdateMenu() {
    if (IsKeyPressed(KEY_ESCAPE)) { quitGame = true; return; }           // ESC izvelne = iziet

    if (IsKeyPressed(KEY_LEFT) || Clicked(TeamCard(0))) opponent = Team::USA;        // izvelamies ASV
    if (IsKeyPressed(KEY_RIGHT) || Clicked(TeamCard(1))) opponent = Team::Germany;   // izvelamies Vaciju

    if (IsKeyPressed(KEY_ONE) || Clicked(MenuButton(0))) StartGame(Difficulty::Easy);          // viegli
    else if (IsKeyPressed(KEY_TWO) || Clicked(MenuButton(1))) StartGame(Difficulty::Medium);   // videji
    else if (IsKeyPressed(KEY_THREE) || Clicked(MenuButton(2))) StartGame(Difficulty::Hard);   // gruti
}

void DrawMenu() {
    int t = static_cast<int>(opponent);                                  // izvelētais pretinieks kā skaitlis

    DrawScaled(playerImg, 60, 120, 110, 110);                            // musu hokejists pa kreisi
    DrawScaled(opponentImg[t], 630, 120, 110, 110);                      // pretinieks pa labi

    DrawTextCentered("HOKEJISTS", WIDTH / 2.0f, 15, 58, RED_C);          // virsraksts

    const char* status = musicStatus;                                    // muzikas teksts
    if (musicLoaded) {                                                   // ja muzika ir
        status = musicOn ? "Mūzika: ieslēgta (M)" : "Mūzika: izslēgta (M)";
    }
    DrawTextEx(font, status, { 10, 10 }, 18, 1, DARK_C);                 // raksta kreisaja augseja stura
    DrawTextEx(font, TextFormat("Spēlētājs: %s", playerName.c_str()), { 10, 32 }, 18, 1, DARK_C);   // speletaja vards

    DrawTextCentered("Pretinieks:", WIDTH / 2.0f, 85, 26, DARK_C);       // uzraksts virs karodziniem

    const char* teamNames[2] = { "ASV", "Vācija" };                      // valstu nosaukumi
    for (int i = 0; i < 2; i++) {                                        // abas kartites
        Rectangle c = TeamCard(i);                                       // kartites vieta
        bool selected = (i == t);                                        // vai si ir izveleta
        bool hover = CheckCollisionPointRec(GetMousePosition(), c);      // vai pele virs

        if (selected) DrawRectangleRounded(Inflate(c, 10, 10), 0.2f, 12, RED_C);      // sarkans ramis izvelētajai
        else if (hover) DrawRectangleRounded(Inflate(c, 4, 4), 0.2f, 12, RED_C);      // mazs ramis, ja pele virs

        DrawRectangleRounded(c, 0.2f, 12, selected ? WHITE_C : Color{ 200, 220, 238, 255 });   // pati kartite

        DrawFlag(flagImg[i], c.x + c.width / 2, c.y + 10, 52);           // karogs
        DrawTextCentered(teamNames[i], c.x + c.width / 2, c.y + 68, 26, DARK_C);   // valsts nosaukums
    }

    DrawTextCentered("Grūtības pakāpe:", WIDTH / 2.0f, 232, 26, DARK_C); // uzraksts virs pogam

    for (int i = 0; i < 3; i++) {                                        // trīs gruteibas pogas
        Rectangle b = MenuButton(i);                                     // pogas vieta
        DrawButton(b, GetInfo(static_cast<Difficulty>(i)).name);         // uzzime pogu

        if (best[i] > 0) {                                               // ja ir labakais laiks
            DrawTextEx(font, TextFormat("Labākais: %ds", best[i]), { b.x + b.width + 12, b.y + 6 }, 22, 1, DARK_C);   // laiks
            DrawTextEx(font, bestName[i].c_str(), { b.x + b.width + 12, b.y + 30 }, 20, 1, RED_C);                     // vards
        }
    }

    DrawTextCentered("Bultiņas: pretinieks   1/2/3: grūtība   M: mūzika   ESC: iziet", WIDTH / 2.0f, 468, 20, DARK_C);   // padomi
}

// spele
void UpdateGame() {
    DifficultyInfo info = GetInfo(difficulty);                           // grutibas dati

    if (IsKeyPressed(KEY_ESCAPE)) { state = State::Menu; return; }       // ESC speles laika = atpakal uz izvelni

    if (!won) {                                                          // ja vel spelejam
        if (IsKeyDown(KEY_W)) player.y -= info.playerSpeed;              // uz augsu
        if (IsKeyDown(KEY_S)) player.y += info.playerSpeed;              // uz leju
        if (IsKeyDown(KEY_A)) player.x -= info.playerSpeed;              // pa kreisi
        if (IsKeyDown(KEY_D)) player.x += info.playerSpeed;              // pa labi

        for (auto& o : obstacles) o->Update();                           // visi pretinieki "pakustas" (stavosie neko nedara)

        player.x = ClampValue(player.x, 0.0f, WIDTH - player.width);     // neizejam ara no loga
        player.y = ClampValue(player.y, 0.0f, HEIGHT - player.height);

        for (auto& o : obstacles) {                                      // parbaudam sadursmes
            if (CheckCollisionRecs(player, o->GetRect())) {              // trapijam pretiniekam
                ResetPlayer();                                           // sakam no jauna
                if (soundsLoaded) PlaySound(hitSound);                   // atskano trapijuma skanu
            }
        }

        if (CheckCollisionRecs(player, goal)) OnWin();                   // sasniedzam vartus - uzvara

        if (!won) seconds = (int)(GetTime() - startTime);                // laiks iet, kamer neesam uzvarejusi
    } else {                                                             // ja uzvarejam, gaidam pogu
        if (Clicked(RetryButton())) StartGame(difficulty);               // atkartot ar to pasu grutibu
        else if (Clicked(MenuBackButton())) state = State::Menu;         // atpakal uz izvelni
    }
}

void DrawGame() {
    DifficultyInfo info = GetInfo(difficulty);                           // grutibas dati
    int i = static_cast<int>(difficulty);                                // grutiba kā skaitlis

    DrawLineEx({ WIDTH / 2.0f, 0 }, { WIDTH / 2.0f, (float)HEIGHT }, 5, RED_C);   // sarkana vidus linija
    for (auto& o : obstacles) {                                          // zimejam pretiniekus
        Rectangle r = o->GetRect();
        DrawScaled(opponentImg[static_cast<int>(opponent)], r.x, r.y, 100, 100);
    }
    DrawScaled(goalImg, goal.x, goal.y, 150, 140);                       // varti
    DrawScaled(playerImg, player.x, player.y, 90, 90);                   // musu hokejists

    DrawTextEx(font, TextFormat("Laiks: %ds", seconds), { 20, 20 }, 30, 1, DARK_C);   // taimeris

    if (!gameTimes[i].empty()) {                                         // ja jau ir iepriekseju speļu laiki
        float sum = 0;                                                   // saskaitisim laikus
        for (int t : gameTimes[i]) sum += t;
        DrawTextEx(font, TextFormat("Vidējais (10): %.1fs", sum / gameTimes[i].size()), { 20, 60 }, 30, 1, DARK_C);   // videjais laiks
    }
    if (best[i] > 0) {                                                   // labakais laiks
        DrawTextEx(font, TextFormat("Labākais: %ds", best[i]), { 20, 100 }, 30, 1, DARK_C);
        DrawTextEx(font, bestName[i].c_str(), { 20, 135 }, 24, 1, RED_C);   // un kam tas pieder
    }

    Vector2 m = MeasureTextEx(font, info.name, 30, 1);                   // grutibas nosaukuma platums
    DrawTextEx(font, info.name, { WIDTH - 20 - m.x, 20 }, 30, 1, RED_C); // grutiba augseja labaja stura
    Texture2D flag = flagImg[static_cast<int>(opponent)];                // pretinieka karogs
    float flagW = 26.0f * flag.width / flag.height;                      // karoga platums
    DrawScaled(flag, WIDTH - 20 - m.x - 12 - flagW, 22, flagW, 26);      // karogs blakus grutibas
    Vector2 n = MeasureTextEx(font, playerName.c_str(), 24, 1);          // varda platums
    DrawTextEx(font, playerName.c_str(), { WIDTH - 20 - n.x, 58 }, 24, 1, DARK_C);   // speletaja vards zem grutibas

    if (won) {                                                           // uzvaras ekrans
        DrawRectangle(0, 0, WIDTH, HEIGHT, { 0, 0, 0, 180 });            // tumsa pari visam
        DrawTextCentered(TextFormat("Lieliski, %s!", playerName.c_str()), WIDTH / 2.0f, 130, 36, WHITE_C);   // vards uzvaras ekrana
        DrawTextCentered(TextFormat("UZVARA! Laiks: %ds", seconds), WIDTH / 2.0f, 190, 60, WHITE_C);   // uzvaras teksts
        if (newRecord) DrawTextCentered("Jauns rekords!", WIDTH / 2.0f, 265, 36, GOLD_C);              // rekords
        if (newRecord && beatenTime > 0) {                               // ja parspejam kadu iepriekseju rekordu
            string old = beatenName.empty() ? "nezināms" : beatenName;   // kam bija iepriekseja rekords
            DrawTextCentered(TextFormat("Pārspēts: %s (%ds)", old.c_str(), beatenTime), WIDTH / 2.0f, 308, 24, WHITE_C);
        }
        DrawButton(RetryButton(), "Atkārtot");                           // poga atkartot
        DrawButton(MenuBackButton(), "Izvēlne");                         // poga izvelne
    }
}

