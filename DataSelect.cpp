#include "DataSelect.h"
#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <ctime>
#include <algorithm>
using namespace std;

// Constructeur
DataSelect::DataSelect(int Contexte, int longeurMots) {
    string path;

    // Définir le chemin du fichier en fonction du contexte
    switch (Contexte) {
        case 1: path = "./data/Actors_Theme.csv"; break;
        case 2: path = "./data/Countries_Theme.csv"; break;
        case 3: path = "./data/Famous_Monuments_Theme.csv"; break;
        case 4: path = "./data/Films_Theme.csv"; break;
        case 5: path = "./data/Football_Players_Theme.csv"; break;
        case 6: path = "./data/Nature_Theme.csv"; break;
        case 7: path = "./data/Singers_Theme.csv"; break;
        case 8: path = "./data/Space_Theme.csv"; break;
        case 9: path = "./data/Technology_Theme.csv"; break;
        default: path = "./data/Actors_Theme.csv"; break;
    }

    // Lire les noms depuis le fichier
    vector<string> names = readWordsFromFile(path);

    // Trier les mots par longueur décroissante pour faciliter la sélection
    sort(names.begin(), names.end(), [](const string& a, const string& b) {
        return a.length() > b.length();
    });

    SelectData = selectWordsOptimized(names, longeurMots);

    // Ajouter des espaces si la longueur cible n'est pas atteinte
    int currentLength = 0;
    for (const string& word : SelectData) {
        currentLength += word.length();
    }

    while (currentLength < longeurMots) {
        int remaining = longeurMots - currentLength;

        // Ajouter des espaces au hasard aux mots déjà sélectionnés
        if (!SelectData.empty()) {
            int randomIndex = rand() % SelectData.size();
            SelectData[randomIndex] += string(min(remaining, 1), ' ');
            currentLength += min(remaining, 1);
        } else {
            // Si aucun mot n'est sélectionné, ajouter directement des espaces
            SelectData.push_back(string(remaining, ' '));
            currentLength += remaining;
        }
    }
}

// Méthode pour lire les mots depuis un fichier CSV
vector<string> DataSelect::readWordsFromFile(const string &filePath) {
    vector<string> names;
    ifstream file(filePath);

    if (!file.is_open()) {
        cerr << "Erreur : impossible d'ouvrir le fichier " << filePath << endl;
        return names;
    }

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string name;
        // Lire la première colonne (Name)
        if (getline(ss, name, ',')) {
            names.push_back(name);
        }
    }

    file.close();
    return names;
}

// Méthode optimisée pour sélectionner des mots
vector<string> DataSelect::selectWordsOptimized(const vector<string> &words, int maxLength) {
    vector<string> selectedWords;
    int currentLength = 0;

    for (const string& word : words) {
        int wordLength = word.length();
        if (currentLength + wordLength <= maxLength) {
            selectedWords.push_back(word);
            currentLength += wordLength;
        }

        // Stopper si la longueur cible est atteinte
        if (currentLength == maxLength) break;
    }

    return selectedWords;
}

// Méthode pour ajouter un mot manuellement à la sélection
void DataSelect::addSelectData(string word) {
    SelectData.push_back(word);
}

// Destructeur
DataSelect::~DataSelect() {}

// Méthode pour récupérer les mots sélectionnés
vector<string> DataSelect::getSelectData() {
    return SelectData;
}
