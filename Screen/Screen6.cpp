#include "../DataSelect.h"
#include <iostream>
#include <conio.h> // Pour _getch() et la gestion des touches
#include "../Labyrinthe.h"
#include "../PlayerLabyrinthe.h"
#include <string>
using namespace std;
#include <string>

class Screen6 {
public: 
void clearScreen() {
    // Fonction pour nettoyer l'écran
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}
    Screen6(int Diff, int contexte,string playerName,int& isWin ,int &ScoreToReturn){
        PlayerLabyrinthe player(Diff, Diff, contexte, playerName);
        bool  continuer = true;
        while (player.getWin() == 0 && continuer) {
            clearScreen(); // Nettoyer l'écran à chaque itération
            Labyrinthe labyrinthe = player.getLabyrinthe();
            labyrinthe.afficherMatrice();
            cout << " Haut gauche (W) ,  ";
            cout << " Haut droite (E) , ";
            cout << " Bas gauche (Z) , ";
            cout << "Bas droite (C)\n";
            cout << "Appuyez sur 'Q' pour quitter.\n";
            cout << "Tapez 1 pour valider le mot ";
            cout << "Tapez 2 pour afficher un indice\n";
            cout << "Score : " << player.getScore() << endl;
            cout << "Mot sélectionné : " << player.getSelectedMot() << endl;
            // Capture des touches avec _getch()
            char key = _getch();
            switch (key) {
                case 72: // Flèche haut
                    player.moveUp();
                    break;
                case 80: // Flèche bas
                    player.moveDown();
                    break;
                case 75: // Flèche gauche
                    player.moveLeft();
                    break;
                case 77: // Flèche droite
                    player.moveRight();
                    break;
                case 'w': // Diagonale haut-gauche
                case 'W':
                    player.moveUpLeft();
                    break;
                case 'e': // Diagonale haut-droite
                case 'E':
                    player.moveUpRight();
                    break;
                case 'z': // Diagonale bas-gauche
                case 'Z':
                    player.moveDownLeft();
                    break;
                case 'c': // Diagonale bas-droite
                case 'C':
                    player.moveDownRight();
                    break;
                case '1':
                    player.ValidPathMot();
                    break;    
                case 'q': // Quitter le jeu
                case 'Q':
                    continuer = false;
                    break;
                case '2':
                    player.afficherIndice();
                    break;                
                default:
                    break; // Ignore les autres touches
            }
        }
        if (player.getWin() == 1) {
          isWin = 1;
          ScoreToReturn = player.getScore();
        } else {
          isWin = 0;
          ScoreToReturn = 0;
        }

    }
};