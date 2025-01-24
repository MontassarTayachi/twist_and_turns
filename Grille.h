#ifndef GRILLE_H
#define GRILLE_H

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <random>
#include "MatriceReduite.h"

using namespace std;

class Grille {
private:
    int Difficulte;
    bool shema_difficulte ;                      // Niveau de difficulté
    vector<vector<char>> grille;          // Grille 2D de caractères
    vector<string>  data;                          // Données d'entrée
    pair<int, int> point_depart;          // Point de départ
    pair<int, int> point_arrivee;         // Point d'arrivée

    // Génère un caractère aléatoire (majuscule ou minuscule)
    char generateRandomChar();

    // Modifie la grille en fonction du niveau de difficulté
    void modifyGrid(vector<vector<char>>& grid, int difficultyPercentage);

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
};

#endif // GRILLE_H
