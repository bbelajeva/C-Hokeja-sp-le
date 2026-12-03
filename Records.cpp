#include "Game.h"
#include <fstream>
#include <sstream>
#include <iostream>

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