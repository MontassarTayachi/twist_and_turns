#include <iostream>
#include <vector>
#include <utility>
#include <string>
#include "Player.h"
#include "Grille_data.h"
#include "Grille.h"
#include "Graph.h"
#include <conio.h>
using namespace std;

void clearScreen() {
    // Fonction pour nettoyer l'écran
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

int main() {
    int Contexte;
    int nb_mots;

     cout << "Enter the contexte: \n Taper 1 pour Actors Theme . \n  Taper 2 pour Countries Theme . \n Taper 3 pour Famous Monuments Theme . \n Taper 4 pour Films Theme . \n Taper 5 pour Football Players Theme . \n Taper 6 pour Nature Theme . \n Taper 7 pour Singers Theme . \n  Taper 8 pour Space Theme . \n Taper 9 pour Technology Theme . \n ";   
    cin >> Contexte;

    cout << "Entrez le nombre de mots: ";
    cin >> nb_mots;

    if (nb_mots <= 0) {
        cerr << "Invalid number of words. Exiting." << endl;
        return 1;
    }

    Grille_data data(Contexte, nb_mots);
    data.displaySelectedWords();
     vector<donne> mots_data = data.getMots();
     vector<string> mots;
    for (int i = 0; i < nb_mots; i++) {
        mots.push_back(mots_data[i].nom);
    }
      int Difficulte ;
        cout << "Entrez la difficulté: ";
        cin >> Difficulte;
        cout << "Entrez le schéma de difficulté: \n1. True\n2. False\n";
        bool shema_difficulte;
        int shema;
        cin >> shema;
        if (shema == 1) {
            shema_difficulte = true;
        } else {
            shema_difficulte = false;
        }
        Grille myGrille(Difficulte,mots,shema_difficulte);
        Graph myGraph(myGrille.getGrille());
    string playerName;
    cout << "Entrez votre nom : ";
    cin >> playerName;
    Player player(playerName, myGrille, myGraph, data);
     while (player.getWin() == 0) {
        clearScreen(); // Nettoyer l'écran à chaque itération
        Grille Grille = player.getGrille();
        Grille.displayGrille();
        cout << "Utilisez les flèches pour vous déplacer, ou les combinaisons pour les mouvements diagonaux :\n";
        cout << " - Haut gauche (W)\n - Haut droite (E)\n - Bas gauche (Z)\n - Bas droite (C)\n";
        cout << "Appuyez sur 'Q' pour quitter.\n";
        cout << "Votre position actuelle est : " << player.getPosition().first << ", " << player.getPosition().second << endl;
        cout <<"Taper 1 pour valider le mot \n";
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
                return 0;
            case '2':
                player.putIndice();
                break;                
            default:
                break; // Ignore les autres touches
        }
    }
    clearScreen();
    if(player.getWin() == 1) {
        cout << "Félicitations,"<<player.getName() <<"vous avez trouvé tous les mots !" << endl;
        cout << "Votre score final est de : " << player.getScore() << endl;
    } else {
        cout << "Vous avez quitté le jeu. Votre score final est de : " << player.getScore() << endl;
    }
     
    return 0;
}