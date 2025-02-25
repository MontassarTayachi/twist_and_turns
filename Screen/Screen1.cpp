#include <iostream>
#include <conio.h>  // Pour _kbhit() et _getch()

using namespace std;

class Screen1 {
public:
    Screen1() {
        showMenu();
        system("cls");
    }

    // Fonction pour définir la couleur de fond
    void setBackground(const string& color) {
        if (color == "red") {
            cout << "\033[41m"; // Rouge
        } else if (color == "blue") {
            cout << "\033[44m"; // Bleu
        } else if (color == "white") {
            cout << "\033[47m"; // Blanc
        } else if (color == "black") {
            cout << "\033[40m"; // Noir (par défaut)
        } else if (color == "green") {
            cout << "\033[42m"; // Vert
        } else if (color == "yellow") {
            cout << "\033[43m"; // Jaune
        } else if (color == "cyan") {
            cout << "\033[46m"; // Cyan
        } else if (color == "magenta") {
            cout << "\033[45m"; // Magenta
        } else if (color == "gray") {
            cout << "\033[100m"; // Gris
        } else if (color == "lightgray") {
            cout << "\033[47m"; // Gris clair
        } else if (color == "lightred") {
            cout << "\033[101m"; // Rouge clair
        } else if (color == "lightgreen") {
            cout << "\033[102m"; // Vert clair
        } else if (color == "lightyellow") {
            cout << "\033[103m"; // Jaune clair
        } else if (color == "lightblue") {
            cout << "\033[104m"; // Bleu clair
        } else if (color == "lightmagenta") {
            cout << "\033[105m"; // Magenta clair
        } else if (color == "lightcyan") {
            cout << "\033[106m"; // Cyan clair
        }
    }

    // Fonction pour réinitialiser la couleur
    void resetColor() {
        cout << "\033[0m";
    }

    void showMenu() {
        int selected = 0;  // 0 pour Start, 1 pour Quit
        bool selectedOption = false;

        while (!selectedOption) {
            system("cls");  // Efface l'écran (Windows)
            resetColor();   // Réinitialise la couleur

            // Affiche le texte de bienvenue
            cout<<"\n\n\n";
            cout <<"\033[38;5;197m\033[40m";
            cout << R"(          
                    __    __    ___  _        __   ___   ___ ___    ___      ______   ___                   
                   |  |__|  |  /  _]| |      /  ] /   \ |   |   |  /  _]    |      | /   \                  
                   |  |  |  | /  [_ | |     /  / |     || _   _ | /  [_     |      ||     |                 
                   |  |  |  ||    _]| |___ /  /  |  O  ||  \_/  ||    _]    |_|  |_||  O  |                 
                   |  `  '  ||   [_ |     /   \_ |     ||   |   ||   [_       |  |  |     |                 
                    \      / |     ||     \     ||     ||   |   ||     |      |  |  |     |                 
                     \_/\_/  |_____||_____|\____| \___/ |___|___||_____|      |__|   \___/                  
                                                                                                     
           ______  __    __  ____ _____ ______       ____  ____   ___        ______  __ __  ____   ____   _____
          |      ||  |__|  ||    / ___/|      |     /    ||    \ |   \      |      ||  |  ||    \ |    \ / ___/
          |      ||  |  |  | |  (   \_ |      |    |  o  ||  _  ||    \     |      ||  |  ||  D  )|  _  (   \_ 
          |_|  |_||  |  |  | |  |\__  ||_|  |_|    |     ||  |  ||  D  |    |_|  |_||  |  ||    / |  |  |\__  |
            |  |  |  `  '  | |  |/  \ |  |  |      |  _  ||  |  ||     |      |  |  |  :  ||    \ |  |  |/  \ |
            |  |   \      /  |  |\    |  |  |      |  |  ||  |  ||     |      |  |  |     ||  .  \|  |  |\    |
            |__|    \_/\_/  |____|\___|  |__|      |__|__||__|__||_____|      |__|   \__,_||__|\_||__|__| \___|
                                                                                                     
                                                                                                    
)" << endl;
cout<<"\033[0m";

            // Affiche les boutons
             resetColor() ;
          
            if (selected == 0) {
                cout << "                              ";
                setBackground("green");
                cout << " > Start";
                resetColor();
                cout << "                     ";
                setBackground("red");
                cout << " Quit " << endl;
                resetColor();
            } else {
                cout << "                              ";
                setBackground("red");
                cout << " Start " ;
                resetColor();
                cout << "                     ";
                setBackground("green");
                cout << " > Quit " << endl;
                resetColor();
            }

            // Gestion des touches
           
                char key = _getch();
                if (key == 75) {  // Flèche gauche
                    selected = 0;
                } else if (key == 77) {  // Flèche droite
                    selected = 1;
                } else if (key == 13) {  // Touche Entrée
                    selectedOption = true;
                }
            
        }

        if (selected == 0) {
            cout << "Starting the game..." << endl;
            // Ajoutez ici le code pour démarrer le jeu
        } else {
     /// quiter le jeu
     exit(0);
        }
    }
};

