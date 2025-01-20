#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace std;

// Directions pour les déplacements (haut, bas, gauche, droite, et diagonales)
const vector<pair<int, int>> directions = {
    {0, 1}, {1, 0}, {0, -1}, {-1, 0}, // Droite, Bas, Gauche, Haut
    {-1, -1}, {-1, 1}, {1, -1}, {1, 1} // Diagonales
};

// Vérifie si une position est valide
bool estValide(int x, int y, int taille, vector<vector<char>> &matrice) {
    return x >= 0 && x < taille && y >= 0 && y < taille && matrice[x][y] == '-';
}

// Fonction pour construire la matrice du labyrinthe
vector<vector<char>> construireMatrice(const string &mot, int taille) {
    // Initialisation de la matrice avec '-'
    vector<vector<char>> matrice(taille, vector<char>(taille, '-'));

    // Initialisation de la génération aléatoire
    srand(time(0));

    // Choisir une case de départ aléatoire
    int x = rand() % taille;
    int y = rand() % taille;

    // Placer le premier caractère du mot
    matrice[x][y] = mot[0];

    // Parcourir les caractères restants du mot
    for (size_t i = 1; i < mot.length(); ++i) {
        // Trouver toutes les positions voisines valides
        vector<pair<int, int>> positionsValides;
        for (const auto &dir : directions) {
            int nx = x + dir.first;
            int ny = y + dir.second;
            if (estValide(nx, ny, taille, matrice)) {
                positionsValides.emplace_back(nx, ny);
            }
        }

        // Si aucune position voisine valide n'est trouvée, retourner une erreur
        if (positionsValides.empty()) {
            cout << "Impossible de placer le mot \"" << mot << "\" dans la matrice." << endl;
            return matrice;
        }

        // Choisir une position voisine valide aléatoire
        auto [nx, ny] = positionsValides[rand() % positionsValides.size()];

        // Placer le caractère suivant du mot
        matrice[nx][ny] = mot[i];

        // Mettre à jour la position courante
        x = nx;
        y = ny;
    }

    return matrice;
}

// Fonction pour afficher la matrice
void afficherMatrice(const vector<vector<char>> &matrice) {
    for (const auto &ligne : matrice) {
        for (char c : ligne) {
            cout << c << " ";
        }
        cout << endl;
    }
}

int main() {
    string mot = "Ahmed";
    int taille = 4;

    // Construire la matrice
    vector<vector<char>> matrice = construireMatrice(mot, taille);

    // Afficher la matrice
    afficherMatrice(matrice);

    return 0;
}
