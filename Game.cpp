#include <iostream>
#include <vector>
#include <utility>
#include <string>
#include "Player.cpp"
#include "Grille_data.h"
#include "Grille.h"
#include "Graph.h"

using namespace std;

int main() {
    int Contexte;
    int nb_mots;

    cout << "Entrez le contexte: \n1. Football Players\n2. International Actors\n3. International Singers\n";
    cin >> Contexte;

    if (Contexte < 1 || Contexte > 3) {
        cerr << "Invalid context selected. Exiting." << endl;
        return 1;
    }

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

    cout << "Bienvenue dans le jeu, " << playerName << "!" << endl;
    cout << "Votre objectif est d'atteindre la destination en formant des mots valides." << endl;

    // Boucle principale du jeu
     myGrille.afficherPoints();
    while (!player.setWin()) {
        // Afficher la grille actuelle
        cout << "Voici la grille actuelle : " << endl;
        // Assurez-vous que la méthode afficher() existe dans Grille
        myGrille.displayGrille(); // Assurez-vous que la méthode displayGrille() existe dans Grille
        // Entrée utilisateur : chemin à parcourir
        cout << "Entrez les coordonnées des cases que vous souhaitez parcourir (format x1 y1 x2 y2 ...): ";
        cout<<"Taper 1 pour avoir un indice si non Taper 0"<<endl;
        int indice;
        cin >> indice;
        if (indice == 1)
        {
            cout << player.getIndice() << endl;
        }
        vector<pair<int, int>> chemin;
        string input;
        getline(cin >> ws, input); // Lecture avec espaces

        // Conversion de l'entrée en vecteur de paires
        stringstream ss(input);
        int x, y;
        while (ss >> x >> y) {
            chemin.emplace_back(x, y);
        }

        // Appel de la méthode de déplacement
        player.deplacer(chemin);

        // Afficher le score actuel
        cout << "Score actuel : " << player.getScore() << endl;

        // Vérification de la victoire
        if (player.setWin()) {
            cout << "Félicitations, vous avez gagné !" << endl;
            break;
        }

        cout << "Continuez à explorer et à former des mots valides." << endl;
    }

    // Affichage final du score
    cout << "Merci d'avoir joué, " << playerName << "!" << endl;
    cout << "Votre score final est : " << player.getScore() << endl;
    cout << "taper 0 pour fermer" << endl;
    int fermer;
    cin >> fermer;
    while (fermer != 0)
    {
            cout << "taper 0 pour fermer" << endl;
            cin >> fermer;
    }
   
    return 0;
}
