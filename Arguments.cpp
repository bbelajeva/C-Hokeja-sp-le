#include "Game.h"
#include <cctype>
#include <stdexcept>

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

        if (a == "easy" || a == "medium" || a == "hard") {               // grutiba
            if (gotDifficulty) throw invalid_argument("Grutibu var noradit tikai vienu reizi!");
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
