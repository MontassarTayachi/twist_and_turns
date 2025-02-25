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
#include "Graph.h"
#include "DataSelect.h"
#include <stack>
#include <queue>
#include <climits>
using namespace std;

Grille::Grille(int Difficulte, vector<string> data, bool shema_difficulte) 
    : Difficulte(Difficulte), data(data), shema_difficulte(shema_difficulte) {
    MatriceReduite matrice(data, shema_difficulte);
    matrice.getMatrice(grille);
    matrice.getPointDepart(point_depart);
    matrice.getPointArrivee(point_arrivee);

    // Initialisation de grilleCopie
    vector<vector<char>> grilleCopie = grille;
    int longeurChemin = 0;
    
    for (size_t i = 0; i < grille.size(); i++) {
        for (size_t j = 0; j < grille[i].size(); j++) {
            grilleCopie[i][j] = (grille[i][j] != '-') ? '-' : ' ';
             if (grille[i][j] != '-') {
                longeurChemin++;
            }
            else {
                grille[i][j] = ' ';}
        }
    }
    // ajouter les murs
       maze = vector<vector<Cell>>(grille.size(), vector<Cell>(grille[0].size(), WALL));
       int diff = Difficulte*(grille.size()*grille[0].size()-longeurChemin)/100 ;
        cout << "Difficulté: " << diff << "%" << endl;
       for (int i = 0 ; i < diff; i++) {
              int x = rand() % grille.size();
              int y = rand() % grille[0].size();
              if (grille[x][y] == ' ') {
                grilleCopie[x][y] = '-';
                grille[x][y] = '-';
              } else {
                i--;
              }
       }
       for (size_t i = 0; i < grille.size(); i++) {
        for (size_t j = 0; j < grille[i].size(); j++) {
           cout << grilleCopie[i][j] << " ";
        }
        cout << endl;
    }

    // Génération de la grille finale
    while (true) {
        Graph newGraph(grilleCopie);
        vector<vector<int>> newadjMatrix = newGraph.getAdjMatrix();
        if (newadjMatrix.empty()) break;

        int sommetStart = 0;
        int sommetArriver = findFarthestVertex(newadjMatrix, sommetStart);
        vector<int> path = dijkstra(newadjMatrix, sommetStart, sommetArriver);
        if (path.empty()) break; // Aucun chemin trouvé, on arrête.

        DataSelect myDataSelect(5, path.size());
        vector<string> words = myDataSelect.getSelectData();

        // Fusion des mots sélectionnés
        string word;
        for (const string& w : words) {
            word += w;
        }
        if (word.size() < path.size()) break; // Protection contre les débordements

        // Affectation des mots à la grille
        for (size_t i = 0; i < path.size(); i++) {
            pair<int, int> ij = newGraph.getij(path[i]);
            grilleCopie[ij.first][ij.second] = '-';
            grille[ij.first][ij.second] = word[i];
        }
    }

    // Conversion de la grille en "maze"
    for (size_t i = 0; i < grille.size(); i++) {
        for (size_t j = 0; j < grille[i].size(); j++) {
            if (grille[i][j] == '-') {
                maze[i][j] = WALL;
            } else {
                maze[i][j] = PATH;
            }
        }
    }
    maze[point_depart.first][point_depart.second] = START;
    cout << "Grille finale" << endl;
}
vector<int> Grille::dijkstra(vector<vector<int>> &adjMatrix, int start, int end) {
    int n = adjMatrix.size();
    vector<int> dist(n, INT_MAX); // Distance minimale depuis le sommet de départ
    vector<int> prev(n, -1);     // Pour reconstruire le chemin
    vector<bool> visited(n, false);

    dist[start] = 0;
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq; // Min-heap
    pq.push({0, start});

    while (!pq.empty()) {
        int u = pq.top().second;
        pq.pop();

        if (visited[u]) continue;
        visited[u] = true;

        for (int v = 0; v < n; ++v) {
            if (adjMatrix[u][v] > 0 && !visited[v]) {
                int newDist = dist[u] + adjMatrix[u][v];
                if (newDist < dist[v]) {
                    dist[v] = newDist;
                    prev[v] = u;
                    pq.push({newDist, v});
                }
            }
        }
    }

    // Construire le chemin depuis `prev`
    vector<int> path;
    if (dist[end] == INT_MAX) return path; // Pas de chemin trouvé

    for (int at = end; at != -1; at = prev[at]) {
        path.push_back(at);
    }
    reverse(path.begin(), path.end());
    return path;
}

int Grille::findFarthestVertex(const std::vector<std::vector<int>>& adjMatrix, int start) {
    int n = adjMatrix.size();                  // Nombre de sommets dans le graphe
    std::vector<int> dist(n, INT_MAX);         // Distances initialisées à l'infini
    std::vector<bool> visited(n, false);      // Indique si un sommet a été visité
    std::queue<int> q;                         // File pour le BFS

    dist[start] = 0;                           // Distance au sommet de départ est 0
    q.push(start);                             // Ajouter le sommet de départ à la file

    while (!q.empty()) {
        int u = q.front();                     // Extraire le sommet de la file
        q.pop();
        visited[u] = true;                     // Marquer comme visité

        for (int v = 0; v < n; ++v) {
            if (adjMatrix[u][v] > 0 && !visited[v]) {  // Vérifier les voisins
                if (dist[u] + adjMatrix[u][v] < dist[v]) {
                    dist[v] = dist[u] + adjMatrix[u][v];  // Mettre à jour la distance
                    q.push(v);                            // Ajouter à la file
                }
            }
        }
    }

    // Trouver le sommet avec la distance maximale
    int farthestVertex = start;
    int maxDistance = 0;

    for (int i = 0; i < n; ++i) {
        if (dist[i] != INT_MAX && dist[i] > maxDistance) {
            maxDistance = dist[i];
            farthestVertex = i;
        }
    }

    return farthestVertex; // Retourner le sommet le plus éloigné
}
void Grille::afficherPoints() const {
    std::cout << "Point de départ : (" << point_depart.first << ", " << point_depart.second << ")" << std::endl;
    std::cout << "Point d'arrivée : (" << point_arrivee.first << ", " << point_arrivee.second << ")" << std::endl;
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
void setBackground(const string& color) {
    if (color == "red") {
        cout << "\033[41m"; // Rouge
    } else if (color == "blue") {
        cout << "\033[44m"; // Bleu
    } else if (color == "white") {
        cout << "\033[47m\033[30m"; // Blanc
    } else if (color == "black") {
        cout << "\033[40m"; // Noir (par défaut)
    }else if (color == "green") {
        cout << "\033[42m";} // Vert
        else if (color == "yellow") {
        cout << "\033[43m";} // Jaune
    }

// Fonction pour réinitialiser la couleur
void resetColor() {
    cout << "\033[0m";
}
void Grille::displayGrille() const {
    cout << endl;
    for (size_t i = 0; i < grille.size(); i++) {
        cout<<"  ";
        for (size_t j = 0; j < grille[i].size(); j++) {
                if (maze[i][j] == WALL) {
                setBackground("black");
                cout <<"   "; // Mur
            } else if (maze[i][j] == START) {
                setBackground("green");
                cout <<" " <<grille[i][j] << " ";
            } else if (maze[i][j] == PATH) {
                setBackground("white");
                cout <<" " <<grille[i][j] << " "; // Chemin
            } else if (maze[i][j] == VISITED) {
                setBackground("red");
                cout <<" " <<grille[i][j] << " "; // Visité
            } else if (maze[i][j] == ENCOUR) {
                setBackground("yellow");
                cout <<" " <<grille[i][j] << " "; // En cours
            } else if (maze[i][j] == INDICE) {
                setBackground("blue");
                cout <<" " <<grille[i][j] << " "; // Indice
        }}
        resetColor();
        cout << endl;
    }
      resetColor();
}
void Grille::setVisted(int x, int y) {
    maze[x][y] = VISITED;
}
void Grille::setUnVisted(int x, int y) {
    maze[x][y] = PATH;
}
void Grille::setEnVisite(int x, int y) {
    maze[x][y] = ENCOUR;
}
void Grille::setRetour(int x, int y) {
    maze[x][y] = PATH;
}
void Grille::setIndice(int x, int y) {
    maze[x][y] = INDICE;
}
bool Grille::isValid(int x, int y) {
    return x >= 0 && x < maze.size() && y >= 0 && y < maze[0].size() && maze[x][y] != WALL;
}
