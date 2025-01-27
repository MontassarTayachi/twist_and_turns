#include "Graph.h"
#include <iostream>
#include <vector>
#include <string>

using namespace std;

Graph::Graph(vector<vector<char>> Grille) {
    numVertices = 0;
    MatriceGrille = vector<vector<int>>(Grille.size(), vector<int>(Grille[0].size(), -1));
    for (int i = 0; i < Grille.size(); i++) {
        for (int j = 0; j < Grille[i].size(); j++) {
            if (Grille[i][j] != '-') {
                MatriceGrille[i][j] = numVertices;
                numVertices++;
            }
        }
    }
    adjMatrix = vector<vector<int>>(numVertices, vector<int>(numVertices, 0));
    Visted = vector<int>(numVertices, 0);
    for (int i = 0; i < MatriceGrille.size(); i++) {
        for (int j = 0; j < MatriceGrille[i].size(); j++) {
            if (MatriceGrille[i][j] != -1) {
                if (i - 1 >= 0) {
                    if (MatriceGrille[i - 1][j] != -1) {
                        adjMatrix[MatriceGrille[i][j]][MatriceGrille[i - 1][j]] = 1;
                    }
                    if (j - 1 >= 0) {
                        if (MatriceGrille[i - 1][j - 1] != -1) {
                            adjMatrix[MatriceGrille[i][j]][MatriceGrille[i - 1][j - 1]] = 1;
                        }
                    }
                    if (j + 1 < MatriceGrille[i].size()) {
                        if (MatriceGrille[i - 1][j + 1] != -1) {
                            adjMatrix[MatriceGrille[i][j]][MatriceGrille[i - 1][j + 1]] = 1;
                        }
                    }
                }
                if (i + 1 < MatriceGrille.size()) {
                    if (MatriceGrille[i + 1][j] != -1) {
                        adjMatrix[MatriceGrille[i][j]][MatriceGrille[i + 1][j]] = 1;
                    }
                    if (j - 1 >= 0) {
                        if (MatriceGrille[i + 1][j - 1] != -1) {
                            adjMatrix[MatriceGrille[i][j]][MatriceGrille[i + 1][j - 1]] = 1;
                        }
                    }
                    if (j + 1 < MatriceGrille[i].size()) {
                        if (MatriceGrille[i + 1][j + 1] != -1) {
                            adjMatrix[MatriceGrille[i][j]][MatriceGrille[i + 1][j + 1]] = 1;
                        }
                    }
                }
                if (j - 1 >= 0) {
                    if (MatriceGrille[i][j - 1] != -1) {
                        adjMatrix[MatriceGrille[i][j]][MatriceGrille[i][j - 1]] = 1;
                    }
                }
                if (j + 1 < MatriceGrille[i].size()) {
                    if (MatriceGrille[i][j + 1] != -1) {
                        adjMatrix[MatriceGrille[i][j]][MatriceGrille[i][j + 1]] = 1;
                    }
                }
            }
        }
    }
}

void Graph::diplays() {
    for (int i = 0; i < MatriceGrille.size(); i++) {
        for (int j = 0; j < MatriceGrille[i].size(); j++) {
            cout << MatriceGrille[i][j] << " ";
        }
        cout << endl;
    }
    cout << endl;
    for (int i = 0; i < numVertices; i++) {
        for (int j = 0; j < numVertices; j++) {
            cout << adjMatrix[i][j] << " ";
        }
        cout << endl;
    }
}

bool Graph::isEdge(int v1, int v2) {
    return adjMatrix[v1][v2] == 1;
}

bool Graph::isEdge(pair<int, int> v1, pair<int, int> v2) {
    return isEdge(MatriceGrille[v1.first][v1.second], MatriceGrille[v2.first][v2.second]);
}

void Graph::setVisited(int sommet) {
    Visted[sommet] = 1;
}

bool Graph::isVisited(int sommet) {
    return Visted[sommet];
}

bool Graph::isAPath(vector<int> path) {
    for (int i = 0; i < path.size() - 1; i++) {
        if (!isEdge(path[i], path[i + 1])) {
            return false;
        }
    }
    return true;
}

vector<vector<int>> Graph::findAllPaths(int start, int end) {
    vector<bool> visited(numVertices, false);
    vector<int> path;
    vector<vector<int>> allPaths;

    findAllPathsUtil(start, end, visited, path, allPaths);

    return allPaths;
}

int Graph::getsommet(int i, int j) {
    return MatriceGrille[i][j];
}

pair<int, int> Graph::getij(int sommet) {
    for (int i = 0; i < MatriceGrille.size(); i++) {
        for (int j = 0; j < MatriceGrille[i].size(); j++) {
            if (MatriceGrille[i][j] == sommet) {
                return make_pair(i, j);
            }
        }
    }
    return make_pair(-1, -1); // Return an invalid pair if not found
}

void Graph::findAllPathsUtil(int current, int destination, vector<bool>& visited, vector<int>& path, vector<vector<int>>& allPaths) {
    path.push_back(current);
    visited[current] = true;

    if (current == destination) {
        allPaths.push_back(path);
    } else {
        for (int i = 0; i < numVertices; i++) {
            if (adjMatrix[current][i] == 1 && !visited[i]) {
                findAllPathsUtil(i, destination, visited, path, allPaths);
            }
        }
    }

    visited[current] = false;
    path.pop_back();
}
 vector<vector<int>> Graph::getAdjMatrix(){
     return adjMatrix;
 }
 int Graph::getnumVertices(){
     return numVertices;
 }
 void Graph::setUnVisted(int sommet){
     Visted[sommet] = 0;
 }