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


class Grille {
private:
    int Difficulte;
    std::vector<std::vector<char>> grille; // 2D character grid
    std:: string  data;
    std:: pair<int, int> point_depart;
    std:: pair<int, int> point_arrivee;
public:
    // Constructor
    Grille( int Difficulte, std :: string  data ) : Difficulte(Difficulte), data(data) {
       
        MatriceReduite matrice(data);
        matrice.getMatrice(grille); 
        matrice.getPointDepart(point_depart);
        matrice.getPointArrivee(point_arrivee);
        modifyGrid(grille, Difficulte);
    }

    // Destructor
    ~Grille() {
        // Nothing to do here
    }

     void afficherPoints() const {
        cout << "Point de départ : (" << point_depart.first << ", " << point_depart.second << ")" << endl;
        cout << "Point d'arrivée : (" << point_arrivee.first << ", " << point_arrivee.second << ")" << endl;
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
std::vector<std::vector<char>> getGrille() const {
    return grille;
}
// Fonction pour modifier la grille en fonction du niveau de difficulté
void modifyGrid(std::vector<std::vector<char>> &grid, int difficultyPercentage) {
    // Calculer le nombre total de cases à remplacer
    int rows = grid.size();
    int cols = grid[0].size();
    int totalCells = rows * cols;
    int cellsModified = 0;
    // Collecter les indices des cases contenant '-'
    std::vector<std::pair<int, int>> emptyCells;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            if (grid[i][j] == '-') {
                cellsModified++;
                emptyCells.emplace_back(i, j);
            }
        }
    }

    // Mélanger les indices des cases vides pour choisir aléatoirement
    std::random_shuffle(emptyCells.begin(), emptyCells.end());
    cellsModified = (cellsModified * difficultyPercentage) / 100;
    // Modifier les cases
    for (int i = 0; i < cellsModified ; ++i) {
        int randemptyCells = rand() % emptyCells.size();
        int row = emptyCells[randemptyCells].first;
        int col = emptyCells[randemptyCells].second;
        emptyCells.erase(emptyCells.begin() + randemptyCells);
        grid[row][col] = generateRandomChar();
    }
}

};


