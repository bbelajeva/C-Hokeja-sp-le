#include "Game.h"
#include <cstdlib>

vector<unique_ptr<Obstacle>> CreateObstacles() {        // izveido pretiniekus
    vector<unique_ptr<Obstacle>> result;                // saraksts, ko atgriezisim
    DifficultyInfo info = GetInfo(difficulty);          // paņemam grutibas datus

    auto isFree = [&](Rectangle r) {                    // lambda: vai sī vieta ir briva
        for (auto& o : result) {                        // parbaudam visus jau izveidotos
            if (CheckCollisionRecs(r, o->GetRect())) return false;      // nedrikst parklaties
        }
        if (CheckCollisionRecs(r, Inflate(player, 200, 200))) return false;   // nedrikst but tuvu man
        if (CheckCollisionRecs(r, Inflate(goal, 150, 150))) return false;     // nedrikst but tuvu vartiem
        return true;                                    // vieta ir laba
    };

    while ((int)result.size() < info.obstacleCount) {   // kamer nav pietiekami pretinieku
        Rectangle r = { (float)RandInt(200, WIDTH - 300), (float)RandInt(50, HEIGHT - 100), 60, 60 };   // random vieta
        if (!isFree(r)) continue;                       // ja vieta nav laba, mekle citu

        if (info.moving) {                              // ja pretinieki kustas
            float vx = RandFloat(info.obstacleSpeed * 0.5f, info.obstacleSpeed) * (rand() % 2 ? 1 : -1);   // random atrums pa x
            float vy = RandFloat(info.obstacleSpeed * 0.5f, info.obstacleSpeed) * (rand() % 2 ? 1 : -1);   // random atrums pa y
            result.push_back(unique_ptr<Obstacle>(new MovingObstacle(r.x, r.y, vx, vy)));   // pievieno kustigu
        } else {
            result.push_back(unique_ptr<Obstacle>(new Obstacle(r.x, r.y)));                 // pievieno stavosu
        }
    }
    return result;                                      // atgriez gatavo sarakstu
}

void ResetPlayer() {                                    // uzliek mani random vieta kreisaja pusē
    bool valid = false;                                 // vai vieta der
    while (!valid) {                                    // kamer neatrodam derigu vietu
        player.x = (float)RandInt(20, 120);             // random x
        player.y = (float)RandInt(50, HEIGHT - 100);    // random y

        valid = true;                                   // sakuma domajam, ka der
        for (auto& o : obstacles) {                     // parbaudam visus pretiniekus
            if (CheckCollisionRecs(player, Inflate(o->GetRect(), 20, 20))) valid = false;   // par tuvu pretiniekam
        }
    }
}

void StartGame(Difficulty d) {                          // saka jaunu speli
    difficulty = d;                                     // iegaumejam gruteibu
    state = State::Playing;                             // pariet uz speli
    won = false;                                        // vel neesam uzvarejusi
    newRecord = false;                                  // vel nav rekorda
    seconds = 0;                                        // laiks no nulles
    startTime = GetTime();                              // iegaumejam sakuma brīdi

    player.x = 50;                                      // sakuma vieta (lai pretinieki nerodas man blakus)
    player.y = HEIGHT / 2.0f;
    obstacles = CreateObstacles();                      // jauni pretinieki
    ResetPlayer();                                      // random sakuma vieta
}

void OnWin() {                                          // kad esam uzvarejusi
    won = true;                                         // atzimejam uzvaru
    if (soundsLoaded) PlaySound(winSound);              // atskano uzvaras skanu
    int i = static_cast<int>(difficulty);               // gruteibu pārveidojam par skaitli 0, 1 vai 2

    gameTimes[i].push_back(seconds);                    // saglabajam so laiku
    if ((int)gameTimes[i].size() > MAX_HISTORY) {       // ja vairak ka 10 laiki
        gameTimes[i].erase(gameTimes[i].begin());       // dzesam vecako
    }

    beatenTime = 0;                                     // vel neviena rekorda nav parspets
    beatenName = "";
    if (best[i] == 0 || seconds < best[i]) {            // ja nav rekorda vai esam ātrāki
        if (best[i] > 0) {                              // ja bija iepriekseja rekords
            beatenTime = best[i];                       // iegaumejam, ko parspejam
            beatenName = bestName[i];
        }
        best[i] = seconds;                              // jauns rekords: laiks
        bestName[i] = playerName;                       // un mans vards
        newRecord = true;
        SaveBestTimes();                                // saglabajam failā
    }
}
