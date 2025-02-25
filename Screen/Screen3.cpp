#include <iostream>
#include <conio.h>  // Pour _kbhit() et _getch()

using namespace std;

class Screen3 {
public:
    Screen3(int& mode_jeux) {
        int selc = 0;  // Sélection par défaut
        bool selectedOption = false;

        while (!selectedOption) {
            system("cls");  // Efface l'écran

            // Affichage du menu
            cout<<"\n\n\n";
            cout <<"\033[38;5;197m\033[40m";
            cout << R"(
                         __                                                                         __     
                  ____  / /  ___  ___   ___ ___        ___ _ ___ _  __ _  ___        __ _  ___  ___/ / ___ 
                 / __/ / _ \/ _ \/ _ \ (_-</ -_)      / _ `// _ `/ /  ' \/ -_)      /  ' \/ _ \/ _  / / -_)
                 \__/ /_//_/\___/\___//___/\__/       \_, / \_,_/ /_/_/_/\__/      /_/_/_/\___/\_,_/  \__/ 
                                                     /___/                                                 
            )" << endl;
            cout<<"\033[0m";
            cout << "\n\n\n";
            cout << "                      Select the game mode : \n\n";
            // Affichage des options du menu avec mise en surbrillance
            if (selc == 0) {
                cout << "                       -> Labyrinth Mode\n";
                cout<<"\033[0m";
                cout << "                         Word-Building Mode\n";
            } else {
                cout << "                         Labyrinth Mode\n";
                cout << "                       -> Word-Building Mode\n";
                cout<<"\033[0m";
            }

            // Récupération de la touche en entrée
            char key = _getch();
            if (key == 72) {  // Flèche haut
                selc = (selc == 0) ? 1 : 0;  // Bascule entre les options
            } else if (key == 80) {  // Flèche bas
                selc = (selc == 1) ? 0 : 1;  // Bascule entre les options
            } else if (key == 13) {  // Touche Entrée
                selectedOption = true;
                mode_jeux = selc + 1;  // Mettre à jour la variable mode_jeux
            }
        }
    }
};
