#include "Grille.h"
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

Grille::Grille(int Difficulte, std::vector<string>  data,bool shema_difficulte) : Difficulte(Difficulte), data(data), shema_difficulte(shema_difficulte) {
    MatriceReduite matrice(data, shema_difficulte);
    matrice.getMatrice(grille); 
    matrice.getPointDepart(point_depart);
    matrice.getPointArrivee(point_arrivee);
    modifyGrid(grille, Difficulte);
}

void Grille::afficherPoints() const {
    std::cout << "Point de départ : (" << point_depart.first << ", " << point_depart.second << ")" << std::endl;
    std::cout << "Point d'arrivée : (" << point_arrivee.first << ", " << point_arrivee.second << ")" << std::endl;
}

void Grille::displayGrille() const {
    std::cout << "   ";
    for (size_t j = 0; j < grille[0].size(); ++j) {
        std::cout << j << " ";
    }
    std::cout << std::endl;

    for (size_t i = 0; i < grille.size(); ++i) {
        std::cout << i << "  ";
        for (size_t j = 0; j < grille[i].size(); ++j) {
            std::cout << grille[i][j] << " ";
        }
        std::cout << std::endl;
    }
}

void Grille::getPoints(std::pair<int, int>& start, std::pair<int, int>& end) const {
    start = point_depart;
    end = point_arrivee;
}

std::pair<int, int> Grille::getPointDepart() const {
    return point_depart;
}

std::pair<int, int> Grille::getPointArrivee() const {
    return point_arrivee;
}

char Grille::generateRandomChar() {
    if (rand() % 2 == 0) {
        return 'A' + rand() % 26; // Lettre majuscule
    } else {
        return 'a' + rand() % 26; // Lettre minuscule
    }
}

std::vector<std::vector<char>> Grille::getGrille() const {
    return grille;
}

void Grille::modifyGrid(std::vector<std::vector<char>> &grid, int difficultyPercentage) {
    int rows = grid.size();
    int cols = grid[0].size();
    int totalCells = rows * cols;
    int cellsModified = 0;

    std::vector<std::pair<int, int>> emptyCells;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            if (grid[i][j] == '-') {
                cellsModified++;
                emptyCells.emplace_back(i, j);
            }
        }
    }

    std::random_shuffle(emptyCells.begin(), emptyCells.end());
    cellsModified = (cellsModified * difficultyPercentage) / 100;

    for (int i = 0; i < cellsModified; ++i) {
        int randemptyCells = rand() % emptyCells.size();
        int row = emptyCells[randemptyCells].first;
        int col = emptyCells[randemptyCells].second;
        emptyCells.erase(emptyCells.begin() + randemptyCells);
        grid[row][col] = generateRandomChar();
    }
}