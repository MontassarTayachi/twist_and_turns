#include "MatriceReduite.h"
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <limits>

using namespace std;

// Directions pour les déplacements (haut, bas, gauche, droite, et diagonales)
const vector<pair<int, int>> directions = {
    {0, 1}, {1, 0}, {0, -1}, {-1, 0}, // Droite, Bas, Gauche, Haut
    {-1, -1}, {-1, 1}, {1, -1}, {1, 1} // Diagonales
};

// Vérifie si un mot peut être placé dans une direction donnée
bool MatriceReduite::canPlaceWord(const vector<vector<char>> &grid, const string &word, int row, int col, int dr, int dc) {
    int rows = grid.size();
    int cols = grid[0].size();

    for (char c : word) {
        if (row < 0 || row >= rows || col < 0 || col >= cols || (grid[row][col] != '-' && grid[row][col] != c)) {
            return false;
        }
        row += dr;
        col += dc;
    }
    return true;
}

// Place un mot dans la grille dans une direction donnée
void MatriceReduite::placeWord(vector<vector<char>> &grid, const string &word, int row, int col, int dr, int dc) {
    for (char c : word) {
        grid[row][col] = c;
        row += dr;
        col += dc;
    }
}

// Place les mots dans la matrice pour le cas `shema_difficulte = false`
bool MatriceReduite::solveWordPlacement(vector<string> &words, vector<vector<char>> &grid, pair<int, int> &startPoint, pair<int, int> &endPoint) {
    int row = 0, col = 0;
    int directionIndex = 0;

    for (size_t i = 0; i < words.size(); ++i) {
        const string &word = words[i];
        bool placed = false;

        for (int attempt = 0; attempt < directions.size(); ++attempt) {
            int dr = directions[directionIndex].first;
            int dc = directions[directionIndex].second;

            if (canPlaceWord(grid, word, row, col, dr, dc)) {
                if (i == 0) {
                    startPoint = {row, col};
                }

                placeWord(grid, word, row, col, dr, dc);

                // Enregistrer la tête du mot dans listSommet
                listSommet.emplace_back(row, col);

                row += (word.length() - 1) * dr;
                col += (word.length() - 1) * dc;

                if (i == words.size() - 1) {
                    endPoint = {row, col};
                }

                row += dr;
                col += dc;
                directionIndex = (directionIndex + 1) % directions.size();
                placed = true;
                break;
            }

            directionIndex = (directionIndex + 1) % directions.size();
        }

        if (!placed) {
            return false; // Impossible de placer le mot
        }
    }

    return true;
}

// Vérifie si une position est valide
bool MatriceReduite::estValide(int x, int y, int taille) {
    return x >= 0 && x < taille && y >= 0 && y < taille && matrice[x][y] == '-';
}

// Construire la matrice du labyrinthe
void MatriceReduite::construireMatrice() {
    int taille = max(3, static_cast<int>(mot.length()));
    matrice = vector<vector<char>>(taille, vector<char>(taille, '-'));

    if (shema_difficulte) {
        srand(time(0));

        bool motPlace = false;
        while (!motPlace) {
            for (auto &ligne : matrice) {
                fill(ligne.begin(), ligne.end(), '-');
            }

            int x = rand() % taille;
            int y = rand() % taille;
            point_depart = {x, y};

            matrice[x][y] = mot[0];
            listSommet.emplace_back(x, y);
            listPoint.erase(listPoint.begin());
            // Enregistrer la tête du mot dans listSommet
            motPlace = true;
            for (size_t i = 1; i < mot.length(); ++i) {
                vector<pair<int, int>> positionsValides;
                for (const auto &dir : directions) {
                    int nx = x + dir.first;
                    int ny = y + dir.second;
                    if (estValide(nx, ny, taille)) {
                        positionsValides.emplace_back(nx, ny);
                    }
                }

                if (positionsValides.empty()) {
                    motPlace = false;
                    break;
                }

                auto [nx, ny] = positionsValides[rand() % positionsValides.size()];
                matrice[nx][ny] = mot[i];

                x = nx;
                y = ny;
                if(listPoint[0] == i && listPoint.size() >=1){
                    listPoint.erase(listPoint.begin());
                    listSommet.emplace_back(x, y);
                    }
            }

            if (motPlace) {
                point_arrivee = {x, y};
            }
        }
    } else {
        if (!solveWordPlacement(mots, matrice, point_depart, point_arrivee)) {
            cerr << "Impossible de placer les mots dans la matrice." << endl;
            exit(1);
        }
    }
}

// Réduit la matrice à sa taille minimale contenant le mot
void MatriceReduite::reduireMatrice() {
    int taille = matrice.size();

    int minX = taille, minY = taille, maxX = -1, maxY = -1;

    for (int i = 0; i < taille; ++i) {
        for (int j = 0; j < taille; ++j) {
            if (matrice[i][j] != '-') {
                minX = min(minX, i);
                minY = min(minY, j);
                maxX = max(maxX, i);
                maxY = max(maxY, j);
            }
        }
    }

    vector<vector<char>> matriceReduite(maxX - minX + 1, vector<char>(maxY - minY + 1, '-'));

    for (int i = minX; i <= maxX; ++i) {
        for (int j = minY; j <= maxY; ++j) {
            matriceReduite[i - minX][j - minY] = matrice[i][j];
        }
    }

    point_depart = {point_depart.first - minX, point_depart.second - minY};
    point_arrivee = {point_arrivee.first - minX, point_arrivee.second - minY};
    for(int i=0;i<listSommet.size();i++){
      listSommet[i].first -= minX;
      listSommet[i].second -= minY;
    }
    matrice = matriceReduite;
}

MatriceReduite::MatriceReduite(const vector<string> &mots, bool shema_difficulte) : mots(mots), shema_difficulte(shema_difficulte) {
    int i=0;
    for (const string &mot : mots) {
        listPoint.push_back(i);
        i+=mot.length();
        this->mot += mot;

    }
    construireMatrice();
    reduireMatrice();
    afficherListeSommet();
    for(int i=0;i<listPoint.size();i++){
      cout<<listPoint[i]<<" ";
    }
    cout<<endl;
}

void MatriceReduite::afficherMatrice() const {
    for (const auto &ligne : matrice) {
        for (char c : ligne) {
            cout << c << " ";
        }
        cout << endl;
    }
}

void MatriceReduite::afficherPoints() const {
    cout << "Point de départ : (" << point_depart.first << ", " << point_depart.second << ")" << endl;
    cout << "Point d'arrivée : (" << point_arrivee.first << ", " << point_arrivee.second << ")" << endl;
}

void MatriceReduite::getMatrice(vector<vector<char>> &matrice) {
    matrice = this->matrice;
}

void MatriceReduite::getPointDepart(pair<int, int> &point_depart) {
    point_depart = this->point_depart;
}

void MatriceReduite::getPointArrivee(pair<int, int> &point_arrivee) {
    point_arrivee = this->point_arrivee;
}

const vector<pair<int, int>>& MatriceReduite::getListSommet() const {
    return listSommet;
}
void MatriceReduite::afficherListeSommet() const {
    for (const auto &sommet : listSommet) {
        cout << "(" << sommet.first << ", " << sommet.second << ") ";
    }
    cout << endl;
}