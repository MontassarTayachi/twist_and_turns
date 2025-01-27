#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include <iostream>
#include <string>

using namespace std;

class Graph {
private:
    vector<vector<int>> adjMatrix;          // Matrice d'adjacence
    vector<vector<int>> MatriceGrille;      // Matrice représentant la grille
    vector<int> Visted;                     // Tableau de sommets visités
    int numVertices;                        // Nombre de sommets

    // Fonction utilitaire pour trouver tous les chemins entre deux sommets
    void findAllPathsUtil(int current, int destination, vector<bool>& visited, vector<int>& path, vector<vector<int>>& allPaths);

public:
    // Constructeur prenant une grille comme paramètre
    Graph(vector<vector<char>> Grille);
    int getnumVertices();
    // Méthodes d'affichage
    void diplays();
    void setUnVisted(int sommet);
    // Méthodes pour vérifier ou manipuler les arêtes
    bool isEdge(int v1, int v2);
    bool isEdge(pair<int, int> v1, pair<int, int> v2);

    // Gestion des sommets visités
    void setVisited(int sommet);
    bool isVisited(int sommet);

    // Vérifie si un chemin donné est valide
    bool isAPath(vector<int> path);

    // Trouve tous les chemins entre deux sommets
    vector<vector<int>> findAllPaths(int start, int end);

    // Méthodes pour obtenir les indices ou sommets de la grille
    int getsommet(int i, int j);
    vector<vector<int>>getAdjMatrix();
    pair<int, int> getij(int sommet);
};

#endif // GRAPH_H
