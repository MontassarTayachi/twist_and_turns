#include "DataSelect.h"
#include <iostream>
#include <conio.h> // Pour _getch() et la gestion des touches
#include "Labyrinthe.h"
#include "PlayerLabyrinthe.h"
using namespace std;
#include <string>
void clearScreen() {
    // Fonction pour nettoyer l'écran
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

int main() {
    int contexte;
    cout << "Enter the contexte: \n Taper 1 pour Actors Theme . \n  Taper 2 pour Countries Theme . \n Taper 3 pour Famous Monuments Theme . \n Taper 4 pour Films Theme . \n Taper 5 pour Football Players Theme . \n Taper 6 pour Nature Theme . \n Taper 7 pour Singers Theme . \n  Taper 8 pour Space Theme . \n Taper 9 pour Technology Theme . \n ";   
    cin >> contexte;
    cout << "Taper Votre Nom : ";
    string playerName;
    cin >> playerName;

    PlayerLabyrinthe player(30, 30, contexte, playerName);

    while (player.getWin() == 0) {
        clearScreen(); // Nettoyer l'écran à chaque itération
        Labyrinthe labyrinthe = player.getLabyrinthe();
        labyrinthe.afficherMatrice();
        cout << "Utilisez les flèches pour vous déplacer, ou les combinaisons pour les mouvements diagonaux :\n";
        cout << " - Haut gauche (W)\n - Haut droite (E)\n - Bas gauche (Z)\n - Bas droite (C)\n";
        cout << "Appuyez sur 'Q' pour quitter.\n";
        cout << "Votre position actuelle est : " << player.getPosition().first << ", " << player.getPosition().second << endl;
        cout <<"Taper 1 pour valider le mot \n";
        cout <<"Taper 2 pour afficher un indice \n";
        cout << "Score : " << player.getScore() << endl;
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
                player.afficherIndice();
                break;                
            default:
                break; // Ignore les autres touches
        }
    }
    if (player.getWin() == 1) {
        clearScreen(); // Nettoyer l'écran à chaque itération
        Labyrinthe labyrinthe = player.getLabyrinthe();
        labyrinthe.afficherMatrice();
        cout << "Bravo " << playerName << " vous avez gagné !" << endl;
    } else {
        cout << "Désolé " << playerName << " vous avez perdu !" << endl;
    }

    return 0;
}
