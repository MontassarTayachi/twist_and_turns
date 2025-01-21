#include <string>
#include <iostream>
#include <vector>
#include "Grille.h"
#include "Graph.h"
#include "Grille_data.h"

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
    string chemin; // Changed from char to string for concatenation
    Grille_data data;

public:
    // Constructor
    Player(const string& playerName, Grille gril, Graph graph1, Grille_data donne)
        : name(playerName), grille(gril), graph(graph1), data(donne), score(0), Win(0), classement(0) {
        chemin = "";  
        position = -1;
        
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
        string motChemin = "";
        string mot = "";

        for (const auto& point : cheminInput) {
            int sommet = graph.getsommet(point.first, point.second);

            // Check if the vertex is already visited
            if (graph.isVisited(sommet)) {
                cout << "Le sommet est déjà visité : " << sommet << endl;
                return;
            }

            // Mark the vertex as visited and build the path and word
            graph.setVisited(sommet);
            motChemin += to_string(sommet);
            mot += grille.getGrille()[point.first][point.second];
        }

        // Validate the path and word
        if (graph.isAPath(chemin + motChemin)) {
            if (data.motExiste(mot)) {
                score += mot.size(); // Increase score based on word length
             //   position = graph.getsommet(cheminInput.back().first, cheminInput.back().second);
                chemin += motChemin; // Update path
                cout << "Le mot existe : " << mot << endl;
                position = graph.getsommet(cheminInput.back().first, cheminInput.back().second);
                cout << "Position actuelle : " << position << endl;
            } else {
                cout << "Le mot n'existe pas : " << mot << endl;
            }
        } else {
            cout << "Le chemin n'existe pas : " << motChemin << endl;
        }
    }
    int getScore() const {
        return score;
    }
    
};
