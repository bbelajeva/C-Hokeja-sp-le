#pragma once

#include "raylib.h"
#include <vector>
#include <memory>
#include <string>

using namespace std;

namespace settings {
    constexpr int WIDTH = 800;
    constexpr int HEIGHT = 500;
    constexpr int FPS = 60;
    constexpr int MAX_HISTORY = 10;
    constexpr float MUSIC_VOLUME = 0.4f;
    constexpr float SFX_VOLUME = 0.6f;
    constexpr int MAX_NAME_LENGTH = 12;

    constexpr float MOVE_MIN_X = 200.0f;
    constexpr float MOVE_MAX_X = 500.0f;
    constexpr float MOVE_MIN_Y = 0.0f;
    constexpr float MOVE_MAX_Y = 400.0f;
}
using namespace settings;

inline const Color WHITE_C = {255, 255, 255, 255};
inline const Color RED_C   = {180, 0, 0, 255};
inline const Color RED_HOV = {225, 45, 45, 255};
inline const Color DARK_C  = {20, 20, 20, 255};
inline const Color ICE_C   = {220, 240, 255, 255};
inline const Color GOLD_C  = {255, 200, 40, 255};

inline const int LATVIAN[22] = {
    0x0101, 0x010D, 0x0113, 0x0123, 0x012B, 0x0137, 0x013C, 0x0146, 0x0161, 0x016B, 0x017E,
    0x0100, 0x010C, 0x0112, 0x0122, 0x012A, 0x0136, 0x013B, 0x0145, 0x0160, 0x016A, 0x017D
};

enum class Difficulty { Easy = 0, Medium = 1, Hard = 2 };
enum class State { NameEntry, Menu, Playing };
enum class Team { USA = 0, Germany = 1 };

struct DifficultyInfo {
    const char* name;
    int obstacleCount;
    float playerSpeed;
    bool moving;
    float obstacleSpeed;
};

class Obstacle {
protected:
    Rectangle rect;
public:
    Obstacle(float x, float y) : rect{x, y, 60, 60} {}
    virtual ~Obstacle() {}
    virtual void Update() {}
    Rectangle GetRect() const { return rect; }
};

class MovingObstacle : public Obstacle {
    float vx, vy;
public:
    MovingObstacle(float x, float y, float vx, float vy)
        : Obstacle(x, y), vx(vx), vy(vy) {}
    void Update() override {
        rect.x += vx;
        rect.y += vy;
        if (rect.x < MOVE_MIN_X) { rect.x = MOVE_MIN_X; vx = -vx; }
        if (rect.x > MOVE_MAX_X) { rect.x = MOVE_MAX_X; vx = -vx; }
        if (rect.y < MOVE_MIN_Y) { rect.y = MOVE_MIN_Y; vy = -vy; }
        if (rect.y > MOVE_MAX_Y) { rect.y = MOVE_MAX_Y; vy = -vy; }
    }
};

// Koplietotie speles dati (definicijas atrodas Globals.cpp)
extern State state;
extern Difficulty difficulty;
extern Team opponent;
extern bool won, newRecord, quitGame, autoStart;
extern Difficulty startDifficulty;
extern string playerName, nameError;
extern int seconds;
extern double startTime;
extern Rectangle player, goal;
extern vector<unique_ptr<Obstacle>> obstacles;
extern vector<int> gameTimes[3];
extern int best[3];
extern string bestName[3];
extern int beatenTime;
extern string beatenName;
extern Texture2D playerImg, goalImg;
extern Texture2D opponentImg[2], flagImg[2];
extern Font font;
extern Music music;
extern bool musicLoaded, musicOn;
extern const char* musicStatus;
extern Sound hitSound, winSound;
extern bool soundsLoaded;

// Konfiguracija un paligfunkcijas
DifficultyInfo GetInfo(Difficulty d);
int RandInt(int a, int b);
float RandFloat(float a, float b);
Rectangle Inflate(Rectangle r, float w, float h);
template <typename T> T ClampValue(T value, T low, T high) {
    if (value < low) return low;
    if (value > high) return high;
    return value;
}
bool IsLetter(int c);
int CountChars(const string& text);

// Rezultati un speles gaita
void LoadBestTimes();
void SaveBestTimes();
vector<unique_ptr<Obstacle>> CreateObstacles();
void ResetPlayer();
void StartGame(Difficulty d);
void OnWin();

// Zimesana un ekrani
void DrawScaled(Texture2D tex, float x, float y, float w, float h);
void DrawFlag(Texture2D tex, float cx, float y, float h);
void DrawTextCentered(const char* text, float cx, float y, float size, Color color);
void DrawButton(Rectangle r, const char* label);
bool Clicked(Rectangle r);
Rectangle MenuButton(int i);
Rectangle TeamCard(int i);
Rectangle RetryButton();
Rectangle MenuBackButton();
void UpdateNameEntry();
void DrawNameEntry();
void UpdateMenu();
void DrawMenu();
void UpdateGame();
void DrawGame();

// Resursi un argumenti
void CheckRequiredFiles();
void LoadImages();
void LoadMyFont();
void LoadMyMusic();
void LoadMySounds();
string ToLower(string text);
void ReadArguments(int argc, char* argv[]);
