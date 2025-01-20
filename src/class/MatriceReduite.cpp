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

class MatriceReduite {
private:
    vector<vector<char>> matrice;
    pair<int, int> point_depart;
    pair<int, int> point_arrivee;
    string mot;

    // Vérifie si une position est valide
    bool estValide(int x, int y, int taille) {
        return x >= 0 && x < taille && y >= 0 && y < taille && matrice[x][y] == '-';
    }

    // Construire la matrice du labyrinthe
    void construireMatrice() {
        int taille = max(3, static_cast<int>(mot.length()));
        matrice = vector<vector<char>>(taille, vector<char>(taille, '-'));

        // Initialisation de la génération aléatoire
        srand(time(0));

        // Choisir une case de départ aléatoire
        int x = rand() % taille;
        int y = rand() % taille;
        point_depart = {x, y}; // Enregistrer le point de départ

        // Placer le premier caractère du mot
        matrice[x][y] = mot[0];

        // Parcourir les caractères restants du mot
        for (size_t i = 1; i < mot.length(); ++i) {
            // Trouver toutes les positions voisines valides
            vector<pair<int, int>> positionsValides;
            for (const auto &dir : directions) {
                int nx = x + dir.first;
                int ny = y + dir.second;
                if (estValide(nx, ny, taille)) {
                    positionsValides.emplace_back(nx, ny);
                }
            }

            // Si aucune position voisine valide n'est trouvée, retourner une erreur
            if (positionsValides.empty()) {
                cout << "Impossible de placer le mot \"" << mot << "\" dans la matrice." << endl;
                return;
            }

            // Choisir une position voisine valide aléatoire
            auto [nx, ny] = positionsValides[rand() % positionsValides.size()];

            // Placer le caractère suivant du mot
            matrice[nx][ny] = mot[i];

            // Mettre à jour la position courante
            x = nx;
            y = ny;
        }

        point_arrivee = {x, y}; // Enregistrer le point d'arrivée
    }

    // Réduit la matrice à sa taille minimale contenant le mot
    void reduireMatrice() {
        int taille = matrice.size();

        int minX = taille, minY = taille, maxX = -1, maxY = -1;

        // Trouver les limites minimales contenant tous les caractères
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

        // Créer une nouvelle matrice réduite
        vector<vector<char>> matriceReduite(maxX - minX + 1, vector<char>(maxY - minY + 1, '-'));

        // Copier les caractères dans la matrice réduite
        for (int i = minX; i <= maxX; ++i) {
            for (int j = minY; j <= maxY; ++j) {
                matriceReduite[i - minX][j - minY] = matrice[i][j];
            }
        }

        // Ajuster les points de départ et d'arrivée par rapport à la nouvelle matrice
        point_depart = {point_depart.first - minX, point_depart.second - minY};
        point_arrivee = {point_arrivee.first - minX, point_arrivee.second - minY};

        // Mettre à jour la matrice
        matrice = matriceReduite;
    }

public:
    // Constructeur
    MatriceReduite(const string &mot) : mot(mot) {
        construireMatrice(); // Construire la matrice avec le mot
        reduireMatrice();    // Réduire la matrice à la taille minimale
    }

    // Fonction pour afficher la matrice
    void afficherMatrice() const {
        for (const auto &ligne : matrice) {
            for (char c : ligne) {
                cout << c << " ";
            }
            cout << endl;
        }
    }

    // Afficher les points de départ et d'arrivée
    void afficherPoints() const {
        cout << "Point de départ : (" << point_depart.first << ", " << point_depart.second << ")" << endl;
        cout << "Point d'arrivée : (" << point_arrivee.first << ", " << point_arrivee.second << ")" << endl;
    }
    void getMatrice(vector<vector<char>> &matrice) {
        matrice = this->matrice;
    }
    void getPointDepart(pair<int, int> &point_depart) {
        point_depart = this->point_depart;
    }
    void getPointArrivee(pair<int, int> &point_arrivee) {
        point_arrivee = this->point_arrivee;
    }
};

