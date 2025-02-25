#include <iostream>
#include <vector>
#include <utility>
#include <string>
#include "../Player.h"
#include "../Grille_data.h"
#include "../Grille.h"
#include "../Graph.h"
#include <conio.h>
using namespace std;
class Screen7 {
public:
void clearScreen() {
    // Fonction pour nettoyer l'écran
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}
    Screen7(int Contexte, int nb_mots,int Difficulte, string playerName,int& isWin ,int &ScoreToReturn){ 
    Grille_data data(Contexte, nb_mots);
    data.displaySelectedWords();
     vector<donne> mots_data = data.getMots();
     vector<string> mots;
    for (int i = 0; i < nb_mots; i++) {
        mots.push_back(mots_data[i].nom);
    }
        bool shema_difficulte;
        if (Difficulte > 2) {
            shema_difficulte = true;
        } else {
            shema_difficulte = false;
        }
        Grille myGrille(Difficulte,mots,shema_difficulte);
        Graph myGraph(myGrille.getGrille());
    Player player(playerName, myGrille, myGraph, data);
    bool  continuer = true;
     while (player.getWin() == 0 && continuer) {
        clearScreen(); // Nettoyer l'écran à chaque itération
        Grille Grille = player.getGrille();
        Grille.displayGrille();
        cout << " Haut gauche (W) , Haut droite (E) , Bas gauche (Z) , Bas droite (C)\n";
        cout << "Appuyez sur 'Q' pour quitter.\n";
        cout <<"Taper 1 pour valider le mot , ";
        cout <<"Taper 2 pour afficher un indice \n";
        cout << "Score : " << player.getScore() << endl;

        if(player.getNbIndice() != 0) {
            string indice = player.getIndice();
            cout << "Indice : " << indice << endl;
        }
         cout << "Selected Mot : " << player.getSelectedMot() << endl;  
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
                player.putIndice();
                break;                
            default:
                break; // Ignore les autres touches
        }
    }
    clearScreen();
    if(player.getWin() == 1) {
        isWin = 1;
        ScoreToReturn = player.getScore();
    } else {
        isWin = 0;
        ScoreToReturn = 0;
    }
    }
};