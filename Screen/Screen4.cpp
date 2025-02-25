#include <iostream>
#include <conio.h>  // Pour _kbhit() et _getch()
using namespace std;
class Screen4 {
public:
    Screen4(int& Diff){
        int selc=0;
        bool selectedOption = false;
        while(!selectedOption){
            system("cls");
            cout<<"\n\n\n";
            cout <<"\033[38;5;197m\033[40m";
            cout<< R"(
                                                   __   _    ___   ___   _               __  __        
                  ___ _ ___ _  __ _  ___       ___/ /  (_)  / _/  / _/  (_) ____ __ __  / / / /_  __ __
                 / _ `// _ `/ /  ' \/ -_)     / _  /  / /  / _/  / _/  / / / __// // / / / / __/ / // /
                 \_, / \_,_/ /_/_/_/\__/      \_,_/  /_/  /_/   /_/   /_/  \__/ \_,_/ /_/  \__/  \_, / 
                /___/                                                                           /___/  
                                                                                                      )"<<endl;
       cout<<"\033[0m";
       cout<<"\n\n\n";
        cout << "                      Select the difficulty : \n\n";
                                                                                                      switch (selc)
        {
        case 0:
            cout << "                       -> Easy\n";
            cout<<"\033[0m";
            cout << "                         Medium\n";
            cout << "                         Hard\n";
            break;
        case 1: 
            cout << "                         Easy\n";
            cout << "                       -> Medium\n";
            cout<<"\033[0m";
            cout << "                         Hard\n";
            break;
        case 2:
            cout << "                         Easy\n";
            cout << "                         Medium\n";
            cout << "                       -> Hard\n";
            cout<<"\033[0m";
            break;
        default:
            break;
        }     
        char key = _getch();
        if (key == 72) {  // Flèche haut
            if (selc == 0) {
                selc = 2;
            } else {
                selc--;
            }
        } else if (key == 80) {  // Flèche bas
            if (selc == 2) {
                selc = 0;
            } else {
                selc++;
            }
        } else if (key == 13) {  // Touche Entrée
            selectedOption = true;
            if (selc==0){
                Diff=20;
            }
            else if (selc==1){
                Diff=30;
            }
            else if (selc==2){
                Diff=40;
            }
        }
        }
    };
   


};

