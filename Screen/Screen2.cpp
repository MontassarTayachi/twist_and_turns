#include <iostream>
#include <conio.h> 
using namespace std;
class Screen2 {
public:
    Screen2(int& contexte) {
       
int cont=0;
bool selectedOption = false;
while (!selectedOption) {
    system("cls");
    cout<<"\n\n\n";
    cout <<"\033[38;5;197m\033[40m";
    cout << R"(
                   ____        __                   __    __                             __              __ 
                  / __/  ___  / /_ ___   ____      / /_  / /  ___       ____ ___   ___  / /_ ___  __ __ / /_
                 / _/   / _ \/ __// -_) / __/     / __/ / _ \/ -_)     / __// _ \ / _ \/ __// -_) \ \ // __/
                /___/  /_//_/\__/ \__/ /_/        \__/ /_//_/\__/      \__/ \___//_//_/\__/ \__/ /_\_\ \__/ 
                                                                                            
                                                                                               )";
 cout<<"\033[0m";                                                                                              
cout<<"\n\n\n";
    if (cont==0){
        cout << "                      Entrez le contexte : \n";
        cout << "                      -> Actors Theme\n";
        cout << "                        Countries Theme\n";
        cout << "                        Famous Monuments Theme\n";
        cout << "                        Films Theme\n";
        cout << "                        Football Players Theme\n";
        cout << "                        Nature Theme\n";
        cout << "                        Singers Theme\n";
        cout << "                        Space Theme\n";
        cout << "                        Technology Theme\n";
    }
    else if ( cont == 1){
        cout << "                      Entrez le contexte : \n";
        cout << "                        Actors Theme\n";
        cout << "                      -> Countries Theme\n";
        cout << "                        Famous Monuments Theme\n";
        cout << "                        Films Theme\n";
        cout << "                        Football Players Theme\n";
        cout << "                        Nature Theme\n";
        cout << "                        Singers Theme\n";
        cout << "                        Space Theme\n";
        cout << "                        Technology Theme\n";
    }
    else if ( cont == 2){
        cout << "                      Entrez le contexte : \n";
        cout << "                        Actors Theme\n";
        cout << "                        Countries Theme\n";
        cout << "                      -> Famous Monuments Theme\n";
        cout << "                        Films Theme\n";
        cout << "                        Football Players Theme\n";
        cout << "                        Nature Theme\n";
        cout << "                        Singers Theme\n";
        cout << "                        Space Theme\n";
        cout << "                        Technology Theme\n";
    }
    else if ( cont == 3){
        cout << "                      Entrez le contexte : \n";
        cout << "                        Actors Theme\n";
        cout << "                        Countries Theme\n";
        cout << "                        Famous Monuments Theme\n";
        cout << "                      -> Films Theme\n";
        cout << "                        Football Players Theme\n";
        cout << "                        Nature Theme\n";
        cout << "                        Singers Theme\n";
        cout << "                        Space Theme\n";
        cout << "                        Technology Theme\n";
    }
    else if ( cont == 4){
        cout << "                      Entrez le contexte : \n";
        cout << "                        Actors Theme\n";
        cout << "                        Countries Theme\n";
        cout << "                        Famous Monuments Theme\n";
        cout << "                        Films Theme\n";
        cout << "                      -> Football Players Theme\n";
        cout << "                        Nature Theme\n";
        cout << "                        Singers Theme\n";
        cout << "                        Space Theme\n";
        cout << "                        Technology Theme\n";
    }
    else if ( cont == 5){
        cout << "                      Entrez le contexte : \n";
        cout << "                        Actors Theme\n";
        cout << "                        Countries Theme\n";
        cout << "                        Famous Monuments Theme\n";
        cout << "                        Films Theme\n";
        cout << "                        Football Players Theme\n";
        cout << "                      -> Nature Theme\n";
        cout << "                        Singers Theme\n";
        cout << "                        Space Theme\n";
        cout << "                        Technology Theme\n"; 
    }
    else if (cont == 6){
        cout << "                      Entrez le contexte : \n";
        cout << "                        Actors Theme\n";
        cout << "                        Countries Theme\n";
        cout << "                        Famous Monuments Theme\n";
        cout << "                        Films Theme\n";
        cout << "                        Football Players Theme\n";
        cout << "                        Nature Theme\n";
        cout << "                      -> Singers Theme\n";
        cout << "                        Space Theme\n";
        cout << "                        Technology Theme\n";
    }
    else if (cont == 7){
        cout << "                      Entrez le contexte : \n";
        cout << "                        Actors Theme\n";
        cout << "                        Countries Theme\n";
        cout << "                        Famous Monuments Theme\n";
        cout << "                        Films Theme\n";
        cout << "                        Football Players Theme\n";
        cout << "                        Nature Theme\n";
        cout << "                        Singers Theme\n";
        cout << "                      -> Space Theme\n";
        cout << "                        Technology Theme\n";
    }
    else if (cont == 8){
        cout << "                      Entrez le contexte : \n";
        cout << "                        Actors Theme\n";
        cout << "                        Countries Theme\n";
        cout << "                        Famous Monuments Theme\n";
        cout << "                        Films Theme\n";
        cout << "                        Football Players Theme\n";
        cout << "                        Nature Theme\n";
        cout << "                        Singers Theme\n";
        cout << "                        Space Theme\n";
        cout << "                      -> Technology Theme\n";
    }
    char key = _getch();
    if (key == 72) {  // Flèche haut
        if (cont == 0) {
            cont = 8;
        } else {
            cont--;
        }
    } else if (key == 80) {  // Flèche bas
        if (cont == 8) {
            cont = 0;
        } else {
            cont++;
        }
    } else if (key == 13) {  // Touche Entrée
        selectedOption = true;
        contexte=cont+1;
    }
}   
}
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

};