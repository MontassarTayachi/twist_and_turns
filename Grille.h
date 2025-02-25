#ifndef GRILLE_H
#define GRILLE_H

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <cstdlib>
#include <ctime>
#include <climits>
#include <random>
#include "MatriceReduite.h"
#include "Grille_data.h"
#include "Grille.h"
#include "Graph.h"
using namespace std;



class Grille {
    enum Cell {
        WALL = 0,
        PATH = 1,
        START = 2,
        VISITED = 3,
        ENCOUR = 4,
        INDICE=5,
    };
private:
    int Difficulte;
    bool shema_difficulte ; 
    vector<vector<Cell>> maze;                    
    vector<vector<char>> grille;          // Grille 2D de caractères
    vector<string>  data;                          // Données d'entrée
    pair<int, int> point_depart;          // Point de départ
    pair<int, int> point_arrivee;         // Point d'arrivée
    // Génère un caractère aléatoire (majuscule ou minuscule)
    char generateRandomChar();
    // Modifie la grille en fonction du niveau de difficulté
    void modifyGrid(vector<vector<char>>& grid, int difficultyPercentage);
    vector<int> dijkstra(vector<vector<int>> &adjMatrix, int start, int end);
    int findFarthestVertex(const vector<vector<int>>& adjMatrix, int start);
public:
    // Constructeur
    Grille(int Difficulte, vector<string>  data, bool shema_difficulte);

    // Destructeur
  
    // Affiche les points de départ et d'arrivée
    void afficherPoints() const;

    // Affiche la grille
    void displayGrille() const;

    // Récupère les points de départ et d'arrivée
    void getPoints(pair<int, int>& start, pair<int, int>& end) const;

    pair<int, int> getPointDepart() const;
    pair<int, int> getPointArrivee() const;

    // Récupère la grille
    vector<vector<char>> getGrille() const;
    void setVisted(int x, int y);
    void setEnVisite(int x, int y);
    void setIndice(int x, int y);
    void setUnVisted(int x, int y);
    bool isValid(int x, int y);
    void setRetour(int x, int y);

};

#endif // GRILLE_H
