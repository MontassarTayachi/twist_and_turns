#ifndef LABYRINTHE_H
#define LABYRINTHE_H
#include <iostream>
#include <vector>
#include <stack>
#include <cstdlib>
#include <ctime>
#include <vector>
#include <queue>
#include <climits>
#include "Graph.h"
#include "DataSelect.h"
#include <algorithm>
using namespace std;

enum Cell {
    WALL = 0,
    PATH = 1,
    START = 2,
    END = 3,
    VISITED = 4,
    ENCOUR = 5,
    INDICE=6,
};
class Labyrinthe {
public:
    Labyrinthe(int width, int height,int contexte);
    ~Labyrinthe();
    void printWordsInLab();
    void printValidChemins();
    void printCheminMots();
    vector<vector<char>> getMatrice() { return matrice; }
    vector<vector<pair<int, int>>> getCheminMots() { return CheminMots; }
    vector<string> getWordsInLab() { return wordsInLab; }
    vector<vector<pair<int, int>>> getValidChemins() { return validChemins; }  
    void afficherMatrice(); 
    pair<int, int> getStartPoint() { return startPoint; }
    pair<int, int> getEndPoint() { return endPoint; }
    bool isValid(int x, int y);
    void setVisted(int x, int y);
    void setUnVisted(int x, int y);
    void setEnVisite(int x, int y);
    void setRetour(int x, int y);
    void setIndice(int x, int y);
    void ClearIndice();
    vector<vector<Cell>> getMaze() const { return maze; }
   private:
    int width;
    int height;
    vector<vector<Cell>> maze;
    vector<vector<char>> matrice;
    vector<vector<pair<int, int>>> validChemins;
    vector<vector<pair<int, int>>> CheminMots;
    vector<string> wordsInLab;
    pair<int, int> startPoint;
    pair<int, int> endPoint;
    void DealateRandemWall(int nb);
    void generateMaze(int startX, int startY);
    void printMaze();
    vector<vector<int>> findAllPathsDijkstra(vector<vector<int>> &adjMatrix, int start, int end);
    vector<int> dijkstra(vector<vector<int>> &adjMatrix, int start, int end);
    int findFarthestVertex(const std::vector<std::vector<int>>& adjMatrix, int start);
    void removePath(vector<vector<int>> &adjMatrix, const vector<int> &path);
    

};

#endif // LABYRINTHE_H