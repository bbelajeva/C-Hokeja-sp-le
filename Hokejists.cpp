//  Hokejists - Sasniedz Vartus!   (C++ + raylib)
//  Sakuma lapa: izvelamies pretinieku (ASV / Vacija) un gruteibas pakapi
//  Gruteibas pakapes: Viegli / Videji / Gruti
//  Good luck and have fun!

#include "raylib.h"       // raylib - grafika, skana un ievade
#include <vector>         // vector masivs
#include <memory>         // unique_ptr
#include <fstream>        // darbs ar failiem
#include <iostream>       // cerr kludu izvadei
#include <stdexcept>      // runtime_error un invalid_argument izņēmumiem
#include <string>         // string argumentu salidzinasanai un vardiem
#include <sstream>        // istringstream - rindas sadalisanai failā
#include <cctype>         // tolower (lai nav butiba lielie/mazie burti)
#include <cstdlib>        // rand un srand
#include <ctime>          // time, lai random butu katru reizi cits

using namespace std;      // lai nav jarakstu std::

// iestatijumi
namespace settings {                      // visi iestatijumi vienuviet
    constexpr int   WIDTH = 800;          // loga platums
    constexpr int   HEIGHT = 500;         // loga augstums
    constexpr int   FPS = 60;             // kadri sekunde
    constexpr int   MAX_HISTORY = 10;     // cik pedejas speles ieskaitam videjaja laika
    constexpr float MUSIC_VOLUME = 0.4f;  // muzikas skalums (0 lidz 1)
    constexpr float SFX_VOLUME = 0.6f;    // skanas efektu skalums (0 lidz 1)
    constexpr int   MAX_NAME_LENGTH = 12; // cik burtu maksimums vardam

    constexpr float MOVE_MIN_X = 200.0f;  // kustigo pretinieku zona: kreisa mala
    constexpr float MOVE_MAX_X = 500.0f;  // laba mala
    constexpr float MOVE_MIN_Y = 0.0f;    // augseja mala
    constexpr float MOVE_MAX_Y = 400.0f;  // apakseja mala
}
using namespace settings;                 // lai var rakstit WIDTH, nevis settings::WIDTH

// Krasas
const Color WHITE_C = { 255, 255, 255, 255 };   // balta
const Color RED_C   = { 180, 0, 0, 255 };       // tumsi sarkana
const Color RED_HOV = { 225, 45, 45, 255 };     // gaisaka sarkana (kad pele virs pogas)
const Color DARK_C  = { 20, 20, 20, 255 };      // gandriz melna teksta krasa
const Color ICE_C   = { 220, 240, 255, 255 };   // ledus fons
const Color GOLD_C  = { 255, 200, 40, 255 };    // zeltaina (rekords)

// latviesu burtu kodi (ā č ē ģ ī ķ ļ ņ š ū ž un lielie)
const int LATVIAN[22] = { 0x0101, 0x010D, 0x0113, 0x0123, 0x012B, 0x0137, 0x013C, 0x0146, 0x0161, 0x016B, 0x017E,
                          0x0100, 0x010C, 0x0112, 0x0122, 0x012A, 0x0136, 0x013B, 0x0145, 0x0160, 0x016A, 0x017D };

// enum un struct
enum class Difficulty { Easy = 0, Medium = 1, Hard = 2 };   // gruteibas pakapes
enum class State { NameEntry, Menu, Playing };              // vards, izvelne vai spele
enum class Team { USA = 0, Germany = 1 };                   // pretinieka valsts

struct DifficultyInfo {        // vienas gruteibas pakapes dati
    const char* name;          // nosaukums, ko rada uz ekrana
    int obstacleCount;         // cik pretinieku
    float playerSpeed;         // musu atrums
    bool moving;               // vai pretinieki kustas
    float obstacleSpeed;       // pretinieku maksimalais atrums
};

DifficultyInfo GetInfo(Difficulty d) {      // atgriez datus pec gruteibas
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

// pretinieki
class Obstacle {                            // parasts pretinieks, kas stav uz vietas
protected:
    Rectangle rect;                         // pretinieka vieta un izmers
public:
    Obstacle(float x, float y) : rect{ x, y, 60, 60 } {}   // konstruktors: uzliek vietu
    virtual ~Obstacle() {}                  // virtual destruktors (vajadzigs mantosanai)
    virtual void Update() {}                // stavosais pretinieks neko nedara
    Rectangle GetRect() const { return rect; }   // atgriez pretinieka taisnsturi
};

class MovingObstacle : public Obstacle {    // kustigs pretinieks (manto no Obstacle)
    float vx, vy;                           // atrums pa x un y
public:
    MovingObstacle(float x, float y, float vx, float vy)
        : Obstacle(x, y), vx(vx), vy(vy) {}      // izsauc bazes konstruktoru un uzliek atrumu

    virtual void Update() {                 // parraksta funkciju: sis kustas
        rect.x += vx;                       // pabida pa x
        rect.y += vy;                       // pabida pa y

        if (rect.x < MOVE_MIN_X) { rect.x = MOVE_MIN_X; vx = -vx; }   // atsitas pret kreiso malu
        if (rect.x > MOVE_MAX_X) { rect.x = MOVE_MAX_X; vx = -vx; }   // atsitas pret labo malu
        if (rect.y < MOVE_MIN_Y) { rect.y = MOVE_MIN_Y; vy = -vy; }   // atsitas pret augsu
        if (rect.y > MOVE_MAX_Y) { rect.y = MOVE_MAX_Y; vy = -vy; }   // atsitas pret apaksu
    }
};

// globalie mainigie
State state = State::NameEntry;             // sakam ar varda ievadi
Difficulty difficulty = Difficulty::Easy;   // izveleta gruteiba
Team opponent = Team::USA;                  // izvelets pretinieks

bool won = false;                           // vai esam uzvarejusi
bool newRecord = false;                     // vai jauns rekords
bool quitGame = false;                      // vai jaaizver spele
bool autoStart = false;                     // vai gruteiba nodota ar komandrindas argumentu
Difficulty startDifficulty = Difficulty::Easy;   // gruteiba no argumenta
string playerName = "";                    // speletaja vards
string nameError = "";                     // kludas ziņojums, ko radam varda ievades laika
int seconds = 0;                            // speles laiks sekundes
double startTime = 0.0;                     // kad spele sakas

Rectangle player = { 50, HEIGHT / 2.0f, 60, 60 };                       // musu hokejists
Rectangle goal = { WIDTH - 220.0f, HEIGHT / 2.0f - 70, 180, 140 };      // varti

vector<unique_ptr<Obstacle>> obstacles;     // visi pretinieki (gan stavosie, gan kustigie)
vector<int> gameTimes[3];                   // pedejo speļu laiki katrai gruteibai
int best[3] = { 0, 0, 0 };                  // labakais laiks katrai gruteibai (0 = nav)
string bestName[3];                         // kuram speletajam ir labakais laiks (tuks = nav vards)
int beatenTime = 0;                         // iepriekseja rekorda laiks, ko tikko parspejam
string beatenName = "";                     // iepriekseja rekorda turetajs

Texture2D playerImg, goalImg;               // musu hokejista un vartu attels
Texture2D opponentImg[2];                   // pretinieku attels: [0] ASV, [1] Vacija
Texture2D flagImg[2];                       // karogi: [0] ASV, [1] Vacija
Font font;                                  // burtveids ar latviesu burtiem

Music music;                                // fona muzika
bool musicLoaded = false;                   // vai muzika ieladeta
bool musicOn = true;                        // vai muzika ieslegta
const char* musicStatus = "";               // teksts, ko radam izvelne

Sound hitSound;                             // skana, kad trapi pretiniekam
Sound winSound;                             // skana, kad uzvari
bool soundsLoaded = false;                  // vai skanas efekti ieladeti

// fails ar labakajiem laikiem
void LoadBestTimes() {
    ifstream f("best_times.txt");           // atver failu lasisanai
    if (!f.is_open()) return;               // ja faila nav (pirma reize), neko nelasam

    int tempTime[3];                        // vispirms lasam pagaidu masivos
    string tempName[3];
    for (int i = 0; i < 3; i++) {           // katrai gruteibai viena rinda: laiks un vards
        string line;
        getline(f, line);                   // nolasa visu rindu
        istringstream ss(line);             // sadalam rindu pa vardiem
        string name;

        if (!(ss >> tempTime[i]) || tempTime[i] < 0 || tempTime[i] > 99999) {   // laiks nav skaitlis vai ir nelogisks
            cerr << "Bridinajums: best_times.txt saturs nav pareizs, labakie laiki tiks nonullēti." << endl;
            return;                         // best paliek nulles
        }
        if (ss >> name) {                   // ja rinda ir ari vards
            if (CountChars(name) > MAX_NAME_LENGTH) {                           // vards par garu - fails bojats
                cerr << "Bridinajums: best_times.txt saturs nav pareizs, labakie laiki tiks nonullēti." << endl;
                return;
            }
            if (name == "-") name = "";     // "-" nozime, ka vardu nezinam
        }
        tempName[i] = name;
    }
    for (int i = 0; i < 3; i++) {           // viss kartiba, kopejam uz best
        best[i] = tempTime[i];
        bestName[i] = tempName[i];
    }
}

void SaveBestTimes() {
    ofstream f("best_times.txt");           // atver failu rakstisanai (veco saturu parraksta)
    for (int i = 0; i < 3; i++) {           // katrai gruteibai viena rinda: laiks un vards
        f << best[i] << " " << (bestName[i].empty() ? "-" : bestName[i]) << endl;
    }
}

// speles logika
vector<unique_ptr<Obstacle>> CreateObstacles() {        // izveido pretiniekus
    vector<unique_ptr<Obstacle>> result;                // saraksts, ko atgriezisim
    DifficultyInfo info = GetInfo(difficulty);          // paņemam gruteibas datus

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

// zimesanas paligfunkcijas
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
Rectangle MenuButton(int i) {                                            // gruteibas pogas
    return { (WIDTH - 300) / 2.0f, 265.0f + i * 65.0f, 300, 55 };
}

Rectangle TeamCard(int i) {                                              // valstu kartites ar karogiem
    return { 250.0f + i * 160.0f, 120.0f, 140, 100 };
}

Rectangle RetryButton() { return { 150, 350, 240, 80 }; }                // poga "Atkartot"
Rectangle MenuBackButton() { return { 410, 350, 240, 80 }; }             // poga "Izvelne"

// varda ievade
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
        } else if (autoStart) {                                          // ja gruteiba bija doma ar argumentu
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
    DifficultyInfo info = GetInfo(difficulty);                           // gruteibas dati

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
        if (Clicked(RetryButton())) StartGame(difficulty);               // atkartot ar to pasu gruteibu
        else if (Clicked(MenuBackButton())) state = State::Menu;         // atpakal uz izvelni
    }
}

void DrawGame() {
    DifficultyInfo info = GetInfo(difficulty);                           // gruteibas dati
    int i = static_cast<int>(difficulty);                                // gruteiba kā skaitlis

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
        DrawTextEx(font, TextFormat("Average (10): %.1fs", sum / gameTimes[i].size()), { 20, 60 }, 30, 1, DARK_C);   // videjais laiks
    }
    if (best[i] > 0) {                                                   // labakais laiks
        DrawTextEx(font, TextFormat("Labākais: %ds", best[i]), { 20, 100 }, 30, 1, DARK_C);
        DrawTextEx(font, bestName[i].c_str(), { 20, 135 }, 24, 1, RED_C);   // un kam tas pieder
    }

    Vector2 m = MeasureTextEx(font, info.name, 30, 1);                   // gruteibas nosaukuma platums
    DrawTextEx(font, info.name, { WIDTH - 20 - m.x, 20 }, 30, 1, RED_C); // gruteiba augseja labaja stura
    Texture2D flag = flagImg[static_cast<int>(opponent)];                // pretinieka karogs
    float flagW = 26.0f * flag.width / flag.height;                      // karoga platums
    DrawScaled(flag, WIDTH - 20 - m.x - 12 - flagW, 22, flagW, 26);      // karogs blakus gruteibai
    Vector2 n = MeasureTextEx(font, playerName.c_str(), 24, 1);          // varda platums
    DrawTextEx(font, playerName.c_str(), { WIDTH - 20 - n.x, 58 }, 24, 1, DARK_C);   // speletaja vards zem gruteibas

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

// resursu ielade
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

// komandrindas argumenti
string ToLower(string text) {                                            // pārvērš tekstu mazajos burtos
    for (char& c : text) c = (char)tolower((unsigned char)c);
    return text;
}

void ReadArguments(int argc, char* argv[]) {                             // nolasa argumentus, piem. Hokejists.exe hard usa
    if (argc > 3) {                                                      // maksimums 2 argumenti (gruteiba un valsts)
        throw invalid_argument("Par daudz arguments!");
    }

    bool gotDifficulty = false;                                          // vai gruteiba jau nordita
    bool gotTeam = false;                                                // vai valsts jau nordita

    for (int i = 1; i < argc; i++) {                                     // argv[0] ir programmas nosaukums, tapec sakam no 1
        string a = ToLower(argv[i]);                                     // argumentu pārvēršam mazajos burtos

        if (a == "easy" || a == "medium" || a == "hard") {               // gruteiba
            if (gotDifficulty) throw invalid_argument("Gruteibu var noradit tikai vienu reizi!");
            gotDifficulty = true;
            autoStart = true;                                            // spele sakas uzreiz, bez izvelnes
            if (a == "easy") startDifficulty = Difficulty::Easy;
            else if (a == "medium") startDifficulty = Difficulty::Medium;
            else startDifficulty = Difficulty::Hard;
        }
        else if (a == "usa" || a == "asv" || a == "germany" || a == "vacija") {   // valsts
            if (gotTeam) throw invalid_argument("Pretinieku var noradit tikai vienu reizi!");
            gotTeam = true;
            opponent = (a == "usa" || a == "asv") ? Team::USA : Team::Germany;
        }
        else {                                                           // nezinams arguments
            throw invalid_argument("Nepareizs arguments: " + a);
        }
    }
}

// main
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