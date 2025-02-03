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
    cout << "Entrez le contexte : \n";
    cout << "1 - Actors Theme\n";
    cout << "2 - Countries Theme\n";
    cout << "3 - Famous Monuments Theme\n";
    cout << "4 - Films Theme\n";
    cout << "5 - Football Players Theme\n";
    cout << "6 - Nature Theme\n";
    cout << "7 - Singers Theme\n";
    cout << "8 - Space Theme\n";
    cout << "9 - Technology Theme\n";
    cout << "Votre choix : ";
    cin >> contexte;

    if (contexte < 1 || contexte > 9) {
        cout << "Choix invalide. Veuillez relancer le programme.\n";
        return 1;
    }

    cout << "Tapez votre nom : ";
    string playerName;
    cin >> playerName;

    PlayerLabyrinthe player(20, 20, contexte, playerName);

    while (player.getWin() == 0) {
        clearScreen(); // Nettoyer l'écran à chaque itération
        Labyrinthe labyrinthe = player.getLabyrinthe();
        labyrinthe.afficherMatrice();
        cout << "Utilisez les flèches pour vous déplacer, ou les combinaisons pour les mouvements diagonaux :\n";
        cout << " - Haut gauche (W)\n";
        cout << " - Haut droite (E)\n";
        cout << " - Bas gauche (Z)\n";
        cout << " - Bas droite (C)\n";
        cout << "Appuyez sur 'Q' pour quitter.\n";
        cout << "Votre position actuelle : " << player.getPosition().first << ", " << player.getPosition().second << endl;
        cout << "Tapez 1 pour valider le mot\n";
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
