#ifndef GRILLE_DATA_H
#define GRILLE_DATA_H

#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <vector>
#include <algorithm>
#include <random>

using namespace std;

// Structure représentant un mot et ses indices
struct donne {
    string nom;
    string indice1;
    string indice2;
    string indice3;
};

class Grille_data {
private:
    vector<donne> mots;  // Liste des mots avec leurs indices
    int Contexte;        // Contexte de la grille (1: Joueurs de football, 2: Acteurs, 3: Chanteurs)

    // Charge les mots à partir d'un fichier CSV
    void loadWordsFromCSV(const string& filename, int numWordsToSelect);

public:
    // Constructeur
    Grille_data(int Contexte, int Nb_mots);

    // Affiche les mots sélectionnés
    void displaySelectedWords() const;

    // Retourne une référence constante aux mots
    const vector<donne>& getMots() const;

    // Vérifie si un mot existe dans la liste
    bool motExiste(const string& mot) const;

    // Retourne le nombre de mots chargés
    int getNb_mots() const;

    // Retourne les mots sélectionnés
    vector<donne> getmots() const;
};

#endif // GRILLE_DATA_H
