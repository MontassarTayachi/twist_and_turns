#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <random>
#include "MatriceReduite.cpp"

struct donne {
    std::string nom;
    std::string indice1;
    std::string indice2;
    std::string indice3;
};

class Grille {
private:
    int Nb_mots;
    int Difficulte;
    std::vector<std::vector<char>> grille; // 2D character grid
    donne* mots; // Array to store selected words and hints
    int Contexte;

public:
    // Constructor
    Grille(int Nb_mots, int Difficulte,int Contexte) : Nb_mots(Nb_mots), Difficulte(Difficulte), Contexte(Contexte) {
        mots = new donne[Nb_mots];
        switch (Contexte)
        {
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
            loadWordsFromCSV("football_players.csv", Nb_mots);
            break;
        }
        // Concaténation des mots pour créer la matrice
        std::string chaines;
        for (int i = 0; i < Nb_mots; i++) {
            chaines += mots[i].nom;
        }

        // Créer une MatriceReduite
        MatriceReduite matrice(chaines);
        matrice.afficherPoints();
        matrice.getMatrice(grille); 
        modifyGrid(grille, Difficulte);
    }

    // Destructor
    ~Grille() {
        delete[] mots;
    }

    // Load words and indices from CSV file
    void loadWordsFromCSV(const std::string& filename, int numWordsToSelect) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            std::cerr << "Error: Unable to open the file " << filename << std::endl;
            return;
        }

        std::vector<donne> allWords;
        std::string line;
        while (std::getline(file, line)) {
            std::istringstream ss(line);
            donne entry;
            if (std::getline(ss, entry.nom, ',') &&
                std::getline(ss, entry.indice1, ',') &&
                std::getline(ss, entry.indice2, ',') &&
                std::getline(ss, entry.indice3)) {
                allWords.push_back(entry);
            }
        }

        file.close();

        if (numWordsToSelect > allWords.size()) {
            std::cerr << "Error: Not enough words in the file to select " << numWordsToSelect << " words." << std::endl;
            return;
        }

        std::random_device rd;
        std::mt19937 g(rd());
        std::shuffle(allWords.begin(), allWords.end(), g);

        for (int i = 0; i < numWordsToSelect; i++) {
            mots[i] = allWords[i];
        }
    }

    // Display selected words
    void displaySelectedWords() const {
        for (int i = 0; i < Nb_mots; ++i) {
            std::cout << "  Nom     : " << mots[i].nom
                      << ", Indice 1: " << mots[i].indice1
                      << ", Indice 2: " << mots[i].indice2
                      << ", Indice 3: " << mots[i].indice3 << std::endl;
        }
    }

    // Display the grille
    void displayGrille() const {
        for (const auto& row : grille) {
            for (char cell : row) {
                std::cout << cell << " ";
            }
            std::cout << std::endl;
        }
    }
  char generateRandomChar() {
    if (rand() % 2 == 0) {
        return 'A' + rand() % 26; // Lettre majuscule
    } else {
        return 'a' + rand() % 26; // Lettre minuscule
    }
}

// Fonction pour modifier la grille en fonction du niveau de difficulté
void modifyGrid(std::vector<std::vector<char>> &grid, int difficultyPercentage) {
    // Calculer le nombre total de cases à remplacer
    int rows = grid.size();
    int cols = grid[0].size();
    int totalCells = rows * cols;
    int cellsToModify = (totalCells * difficultyPercentage) / 100;

    // Collecter les indices des cases contenant '-'
    std::vector<std::pair<int, int>> emptyCells;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            if (grid[i][j] == '-') {
                emptyCells.emplace_back(i, j);
            }
        }
    }

    // Mélanger les indices des cases vides pour choisir aléatoirement
    std::random_shuffle(emptyCells.begin(), emptyCells.end());

    // Modifier les cases
    for (int i = 0; i < cellsToModify && i < emptyCells.size(); ++i) {
        int row = emptyCells[i].first;
        int col = emptyCells[i].second;
        grid[row][col] = generateRandomChar();
    }
}

};

int main() {
    int Nb_mots ;
    int Difficulte ;
    std::cout << "Entrez le nombre de mots: ";
    std::cin >> Nb_mots;
    std::cout << "Entrez la difficulté: ";
    std::cin >> Difficulte;
    std::cout << "Entrez le contexte: \n1. Football Players\n2. International Actors\n3. International Singers\n";
    int Contexte;
    std::cin >> Contexte;
    Grille myGrille(Nb_mots, Difficulte,Contexte); // Create a Grille object
    myGrille.displayGrille(); // Display the final grille
    myGrille.displaySelectedWords(); // Debug: display the selected words and hints
    return 0;
}
