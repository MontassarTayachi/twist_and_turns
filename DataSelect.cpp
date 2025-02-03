#include "DataSelect.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <random>
#include <algorithm>

// Constructeur
DataSelect::DataSelect(int Contexte, int longeurMots) {
    std::string path;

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

    // Lire les mots depuis le fichier
    std::vector<std::string> noms = readWordsFromFile(path);

    // Sélectionner les mots avec randomisation
    SelectData = selectWordsOptimized(noms, longeurMots);

    // Ajouter des espaces si la longueur cible n'est pas atteinte
    int currentLength = 0;
    for (const std::string& word : SelectData) {
        currentLength += word.length();
    }

    while (currentLength < longeurMots) {
        int remaining = longeurMots - currentLength;

        // Ajouter des espaces si nécessaire
        if (!SelectData.empty()) {
            int randomIndex = rand() % SelectData.size();
            SelectData[randomIndex] += std::string(std::min(remaining, 1), ' ');
            currentLength += std::min(remaining, 1);
        } else {
            SelectData.push_back(std::string(remaining, ' '));
            currentLength += remaining;
        }
    }
}

// Méthode pour lire les mots depuis un fichier CSV
std::vector<std::string> DataSelect::readWordsFromFile(const std::string &filePath) {
    std::vector<std::string> noms;
    std::ifstream file(filePath);

    if (!file.is_open()) {
        std::cerr << "Erreur : impossible d'ouvrir le fichier " << filePath << std::endl;
        return noms;
    }

    std::string line;
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string nom;
        // Lire la première colonne (nom)
        if (std::getline(ss, nom, ',')) {
            noms.push_back(nom);
        }
    }

    file.close();
    return noms;
}

// Méthode optimisée pour sélectionner des mots avec randomisation
std::vector<std::string> DataSelect::selectWordsOptimized(const std::vector<std::string> &words, int maxLength) {
    std::vector<std::string> shuffledWords = words;

    // Mélanger les mots
    std::random_device rd;
    std::mt19937 gen(rd());
    std::shuffle(shuffledWords.begin(), shuffledWords.end(), gen);

    // Sélectionner les mots
    std::vector<std::string> selectedWords;
    int currentLength = 0;

    for (const std::string& word : shuffledWords) {
        int wordLength = word.length();
        if (currentLength + wordLength <= maxLength) {
            selectedWords.push_back(word);
            currentLength += wordLength;
        }
        if (currentLength == maxLength) break;
    }

    return selectedWords;
}

// Méthode pour ajouter un mot manuellement à la sélection
void DataSelect::addSelectData(std::string word) {
    SelectData.push_back(word);
}

// Destructeur
DataSelect::~DataSelect() {}

// Méthode pour récupérer les mots sélectionnés
std::vector<std::string> DataSelect::getSelectData() {
    return SelectData;
}
