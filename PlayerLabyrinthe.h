#ifndef PLAYERLABYRINTHE_H
#define PLAYERLABYRINTHE_H
#include <iostream>
#include <vector>
#include <stack>
#include <cstdlib>
#include <ctime>
#include "Labyrinthe.h"
#include "Graph.h"
#include <string>
using namespace std;

class PlayerLabyrinthe {
public:
    PlayerLabyrinthe(int width, int height, int contexte, string playerName);
    ~PlayerLabyrinthe();
    void moveUp();
    void moveDown();
    void moveLeft();
    void moveRight();
    void moveUpRight();
    void moveUpLeft();
    void moveDownRight();
    void moveDownLeft();
    string getSelectedMot();
    void move(int deltaX, int deltaY);
    void ValidPathMot();
    Labyrinthe& getLabyrinthe() { return labyrinthe; }
    pair<int, int> getPosition() { return position; }
    int getWin() { return Win; }
    int getScore() { return score; }
    void afficherIndice();

private:
    string name;
    int score;
    Labyrinthe labyrinthe;
    Graph graph;
    int Win;
    int nbIndice;
    pair<int, int> position;
    int classement;
    vector<pair<int, int>> sausChemins;
    vector<vector<pair<int, int>>> validPath;

};

#endif // PLAYERLABYRINTHE_H