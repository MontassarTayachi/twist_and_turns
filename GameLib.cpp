#include "DataSelect.h"
#include <iostream>
#include <conio.h> // Pour _getch() et la gestion des touches
#include "Labyrinthe.h"
#include "PlayerLabyrinthe.h"
#include "./Screen/Screen1.cpp"
#include "./Screen/Screen2.cpp"
#include "./Screen/Screen3.cpp"
#include "./Screen/Screen4.cpp"
#include "./Screen/Screen5.cpp"
#include "./Screen/Screen6.cpp"
#include "./Screen/Screen7.cpp"
#include "./Screen/Screen8.cpp"
#include "./Screen/Screen9.cpp"

int main() {
    Screen1 screen1;
    int contexte;
    Screen2 screen2(contexte);
    int mode_jeux;
    Screen3 screen3(mode_jeux);
    int Diff;
    Screen4 screen4(Diff);
    string playerName;
    Screen5 screen5(playerName);
    PlayerLabyrinthe player(Diff, Diff, contexte, playerName);
    int isWin=0 ;
    int Score = 0;
    if (mode_jeux == 1) {
        Screen6 screen6(Diff, contexte, playerName, isWin, Score);
    } else {
        int nb_mots;
        Screen8 screen8(nb_mots);
        Screen7 screen7(contexte, nb_mots, Diff, playerName,isWin, Score);
    }
    Screen9 screen9(isWin, Score);
    return 0;
}
