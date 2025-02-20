#ifndef PLAYER_H
#define PLAYER_H
#include "Grille.h"
#include "Graph.h"  
#include "Grille_data.h"
#include <vector>
#include <utility>
#include <string>
using namespace std;

class Player {
public:
    Player(const string& playerName, Grille gril, Graph graph1, Grille_data donne);
    bool setWin();
    int getScore() const;
    void moveUp();
    void moveDown();
    void moveLeft();
    void moveRight();
    void moveUpRight();
    void moveUpLeft();
    void moveDownRight();
    void moveDownLeft();
    int getNbIndice(){return nb_indice;}
    void move(int deltaX, int deltaY);
    pair<int, int> getPosition(){return position;}
    Grille getGrille(){return grille;}
    void ValidPathMot();
    int getWin(){return Win;}
    string getIndice();
    string getSelectedMot();
    string getName() { return name; } 
    void putIndice(){nb_indice++;cout << nb_indice << endl;}
private:
    string name;
    int score;
    pair<int, int> position;
    int Win;
    int numero_mot;
    int nb_indice;
    vector<pair<int, int>> sausChemins;
    vector<vector<pair<int, int>>> validPath;
    Grille grille;
    Graph graph;
    Grille_data data;
    vector<donne> mots_data;
    vector<string> mots;
};

#endif // PLAYER_H