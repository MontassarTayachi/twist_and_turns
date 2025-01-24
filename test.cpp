#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;

// Directions: {row_offset, col_offset}
const vector<pair<int, int>> directions = {
    {0, 1},   // droite
    {1, 0},   // bas
    {0, -1},  // gauche
    {-1, 0},  // haut
    {-1, -1}, // haut-gauche
    {-1, 1},  // haut-droite
    {1, -1},  // bas-gauche
    {1, 1}    // bas-droite
};

// Vérifie si un mot peut être placé dans une direction donnée
bool canPlaceWord(const vector<vector<char>> &grid, const string &word, int row, int col, int dr, int dc) {
    int rows = grid.size();
    int cols = grid[0].size();

    for (char c : word) {
        if (row < 0 || row >= rows || col < 0 || col >= cols || (grid[row][col] != '.' && grid[row][col] != c)) {
            return false;
        }
        row += dr;
        col += dc;
    }
    return true;
}

// Place un mot dans la grille dans une direction donnée
void placeWord(vector<vector<char>> &grid, const string &word, int row, int col, int dr, int dc) {
    for (char c : word) {
        grid[row][col] = c;
        row += dr;
        col += dc;
    }
}

// Affiche la grille
void printGrid(const vector<vector<char>> &grid) {
    for (const auto &row : grid) {
        for (char c : row) {
            cout << (c == '.' ? '-' : c) << ' ';
        }
        cout << endl;
    }
}

// Fonction pour résoudre le placement des mots
bool solveWordPlacement(vector<string> &words, vector<vector<char>> &grid, pair<int, int> &startPoint, pair<int, int> &endPoint) {
    // Position initiale
    int row = 0, col = 0;
    int directionIndex = 0;

    for (size_t i = 0; i < words.size(); ++i) {
        const string &word = words[i];
        bool placed = false;

        // Essaye de placer le mot dans toutes les directions possibles
        for (int attempt = 0; attempt < directions.size(); ++attempt) {
            int dr = directions[directionIndex].first;
            int dc = directions[directionIndex].second;

            if (canPlaceWord(grid, word, row, col, dr, dc)) {
                if (i == 0) {
                    startPoint = {row, col}; // Enregistre le point de départ du premier mot
                }

                placeWord(grid, word, row, col, dr, dc);

                // Met à jour la position pour commencer après le dernier caractère du mot
                row += (word.length() - 1) * dr;
                col += (word.length() - 1) * dc;

                // Si c'est le dernier mot, enregistre le point de fin
                if (i == words.size() - 1) {
                    endPoint = {row, col};
                }

                // Avance d'une case dans la direction actuelle pour éviter de réutiliser la même position
                row += dr;
                col += dc;

                // Change de direction pour le prochain mot
                directionIndex = (directionIndex + 1) % directions.size();
                placed = true;
                break;
            }

            // Essaye la prochaine direction
            directionIndex = (directionIndex + 1) % directions.size();
        }

        if (!placed) {
            return false; // Impossible de placer le mot
        }
    }

    return true;
}

int main() {
    // Initialisation de la grille
    int rows = 21, cols = 21;
    vector<vector<char>> grid(rows, vector<char>(cols, '.'));

    // Liste des mots à placer
    vector<string> words = {"Perisic", "Cannavaro", "Pedri"};

    // Points de départ et de fin
    pair<int, int> startPoint, endPoint;

    // Résolution
    if (solveWordPlacement(words, grid, startPoint, endPoint)) {
        // Affichage de la grille si les mots ont été placés avec succès
        printGrid(grid);

        // Affichage des coordonnées
        cout << "Point de départ : (" << startPoint.first << ", " << startPoint.second << ")" << endl;
        cout << "Point d'arrivée : (" << endPoint.first << ", " << endPoint.second << ")" << endl;
    } else {
        cout << "Impossible de trouver une solution pour placer tous les mots." << endl;
    }

    return 0;
}
