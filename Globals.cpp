#include "Game.h"

State state = State::NameEntry;             // sakam ar varda ievadi
Difficulty difficulty = Difficulty::Easy;   // izveleta grutiba
Team opponent = Team::USA;                  // izvelets pretinieks

bool won = false;                           // vai esam uzvarejusi
bool newRecord = false;                     // vai jauns rekords
bool quitGame = false;                      // vai jaaizver spele
bool autoStart = false;                     // vai grutiba nodota ar komandrindas argumentu
Difficulty startDifficulty = Difficulty::Easy;   // grutiba no argumenta
string playerName = "";                    // speletaja vards
string nameError = "";                     // kludas ziņojums, ko radam varda ievades laika
int seconds = 0;                            // speles laiks sekundes
double startTime = 0.0;                     // kad spele sakas

Rectangle player = { 50, HEIGHT / 2.0f, 60, 60 };                       // musu hokejists
Rectangle goal = { WIDTH - 220.0f, HEIGHT / 2.0f - 70, 180, 140 };      // varti

vector<unique_ptr<Obstacle>> obstacles;     // visi pretinieki (gan stavosie, gan kustigie)
vector<int> gameTimes[3];                   // pedejo speļu laiki katrai grutibai
int best[3] = { 0, 0, 0 };                  // labakais laiks katrai grutibai (0 = nav)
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
