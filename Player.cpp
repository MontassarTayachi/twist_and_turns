#include <string>
#include <iostream>
#include <vector>
#include "Grille.h"
#include "Graph.h"
#include "Grille_data.h"
#include <list>
using namespace std;

class Player {
private:
    string name;
    int score;
    Grille grille;
    Graph graph;
    int Win;
    int position;
    int classement;
    int numero_mot;
    int nb_indice;
    vector<int> chemin; // Changed from char to string for concatenation
    Grille_data data;

public:
    // Constructor
    Player(const string& playerName, Grille gril, Graph graph1, Grille_data donne)
        : name(playerName), grille(gril), graph(graph1), data(donne), score(0), Win(0), classement(0) { 
        position = -1;
        numero_mot = 0;  
        nb_indice = 0;
    }

    // Function to check if the player has won
    bool setWin() {
        if (position == graph.getsommet(grille.getPointArrivee().first, grille.getPointArrivee().second)) {
            Win = 1;
            return true;
        }
        return false;
    }
 

    // Function to move the player along a path

  void deplacer(const vector<pair<int, int>>& cheminInput) {
    string mot = "";
    vector<int> sommetVisite;

    for (const auto& point : cheminInput) {
        int sommet = graph.getsommet(point.first, point.second);

        // Vérifier si le sommet est déjà visité
        if (graph.isVisited(sommet)) {
            cout << "Le sommet est déjà visité : " << sommet << endl;
            return;
        }

        sommetVisite.push_back(sommet);
        mot += grille.getGrille()[point.first][point.second]; // Construction du mot
    }

    // Validation du chemin et du mot
    vector<int> Newchema = chemin;
    //add les valeur dans le sommetVisite dans new chemin
    for (int i = 0; i < sommetVisite.size(); i++) {
        Newchema.push_back(sommetVisite[i]);
    }
    if (graph.isAPath(Newchema)) {
        if (data.motExiste(mot)) {
            // Marquer les sommets comme visités
            for (const auto& sommet : sommetVisite) {
                graph.setVisited(sommet);
            }

            score += mot.size()*10; // Augmenter le score en fonction de la longueur du mot
            chemin = Newchema; // Mettre à jour le chemin
            position = graph.getsommet(cheminInput.back().first, cheminInput.back().second); // Mettre à jour la position
            cout << "Le mot existe : " << mot << endl;
            pair<int, int> point = graph.getij(position);
            nb_indice = 0;
            numero_mot++;
            cout << "Position actuelle : " << point.first << ", " << point.second << endl;
        } else {
            cout << "Le mot n'existe pas : " << mot << endl;
        }
    } else {
       cout << "Le chemin n'est pas valide." << endl;
    }
}

    int getScore() const {
        return score;
    }
    string getIndice(){
    vector<donne> mots = data.getMots();
    nb_indice++;
    switch (nb_indice) {
            case 1:
                score -= 5;
                return mots[numero_mot].indice1;
            case 2:
                score -= 10;
                return mots[numero_mot].indice2;
            case 3:
                score -= 15;
                return mots[numero_mot].indice3;
            default:
                return "Tous les indices pour ce mot ont été utilisés.";
        } 
     }
};
