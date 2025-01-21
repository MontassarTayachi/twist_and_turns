#include "Grille_data.h"
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <vector>
#include <algorithm>
#include <random>

using namespace std;

// Constructeur
Grille_data::Grille_data(int Contexte, int Nb_mots) : Contexte(Contexte) {
    switch (Contexte) {
        case 1:
            loadWordsFromCSV("football_players.csv", Nb_mots);
            break;
        case 2:
            loadWordsFromCSV("international_actors.csv", Nb_mots);
            break;
        case 3:
            loadWordsFromCSV("international_singers.csv", Nb_mots);
            break;
        default:
            cerr << "Invalid context. Defaulting to Football Players." << endl;
            loadWordsFromCSV("football_players.csv", Nb_mots);
            break;
    }
}

// Charge les mots à partir d'un fichier CSV
void Grille_data::loadWordsFromCSV(const string& filename, int numWordsToSelect) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error: Unable to open the file " << filename << endl;
        return;
    }

    vector<donne> allWords;
    string line;
    while (getline(file, line)) {
        istringstream ss(line);
        donne entry;
        if (getline(ss, entry.nom, ',') &&
            getline(ss, entry.indice1, ',') &&
            getline(ss, entry.indice2, ',') &&
            getline(ss, entry.indice3)) {
            allWords.push_back(entry);
        }
    }

    file.close();

    if (numWordsToSelect > allWords.size()) {
        cerr << "Error: Not enough words in the file to select " << numWordsToSelect << " words." << endl;
        return;
    }

    random_device rd;
    mt19937 g(rd());
    shuffle(allWords.begin(), allWords.end(), g);

    mots.assign(allWords.begin(), allWords.begin() + numWordsToSelect);
}

// Affiche les mots sélectionnés
void Grille_data::displaySelectedWords() const {
    for (const auto& mot : mots) {
        cout << "Nom: " << mot.nom
             << ", Indice 1: " << mot.indice1
             << ", Indice 2: " << mot.indice2
             << ", Indice 3: " << mot.indice3 << endl;
    }
}

// Retourne une référence constante aux mots
const vector<donne>& Grille_data::getMots() const {
    return mots;
}

// Vérifie si un mot existe dans la liste
bool Grille_data::motExiste(const string& mot) const {
    return any_of(mots.begin(), mots.end(), [&mot](const donne& d) {
        return d.nom == mot;
    });
}