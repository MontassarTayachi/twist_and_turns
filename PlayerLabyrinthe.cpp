#include "PlayerLabyrinthe.h"
#include <iostream>
#include <vector>
#include <stack>
#include <cstdlib>
#include <ctime>

using namespace std;

void PlayerLabyrinthe::move(int deltaX, int deltaY) {
    int newX = position.first + deltaX;
    int newY = position.second + deltaY;

    if (labyrinthe.isValid(newX, newY)) {
        pair<int, int> newPos = {newX, newY};

        // Vérification pour le retour en arrière
        if (position != labyrinthe.getStartPoint() && 
            !sausChemins.empty() && sausChemins.size() > 1 && sausChemins[sausChemins.size() - 2] == newPos) {
            
            graph.setUnVisted(graph.getsommet(position.first, position.second));
            labyrinthe.setRetour(position.first, position.second);
            sausChemins.pop_back();
            position = newPos;
            return;
        }

        // Vérification des conditions de déplacement
        int sommet = graph.getsommet(newX, newY);
        if (graph.isVisited(sommet) || !graph.isEdge(graph.getsommet(position.first, position.second), sommet)) {
            return;
        }

        // Mise à jour de la position
        position = newPos;
        graph.setVisited(sommet);
        sausChemins.push_back(position);
        labyrinthe.setEnVisite(position.first, position.second);
    }
}

void PlayerLabyrinthe::moveUp() {
    move(-1, 0);
}

void PlayerLabyrinthe::moveDown() {
    move(1, 0);
}

void PlayerLabyrinthe::moveLeft() {
    move(0, -1);
}

void PlayerLabyrinthe::moveRight() {
    move(0, 1);
}

void PlayerLabyrinthe::moveUpRight() {
    move(-1, 1);
}

void PlayerLabyrinthe::moveUpLeft() {
    move(-1, -1);
}

void PlayerLabyrinthe::moveDownRight() {
    move(1, 1);
}

void PlayerLabyrinthe::moveDownLeft() {
    move(1, -1);
}

// Constructeur
PlayerLabyrinthe::PlayerLabyrinthe(int width, int height, int contexte, string playerName)
    : labyrinthe(width, height, contexte),
      name(playerName),
      score(0),
      Win(0),
      classement(0),
      graph(labyrinthe.getMatrice()) { // Passe la matrice du labyrinthe au graphe
    position = labyrinthe.getStartPoint();
    cout << "Point de départ : " << position.first << ", " << position.second << endl;
}

// Destructeur
PlayerLabyrinthe::~PlayerLabyrinthe() {}

// Getter pour le labyrinthe
Labyrinthe PlayerLabyrinthe::getLabyrinthe() {
    return labyrinthe;
}
string trim(const string& str) {
    size_t start = str.find_first_not_of(" \t\n\r\f\v"); // Trouve le premier caractère non espace
    size_t end = str.find_last_not_of(" \t\n\r\f\v");   // Trouve le dernier caractère non espace

    if (start == string::npos || end == string::npos) {
        return ""; // Si la chaîne est vide ou contient uniquement des espaces
    }

    return str.substr(start, end - start + 1); // Retourne la sous-chaîne sans espaces
}
void PlayerLabyrinthe::ValidPathMot(){
    vector<vector<char>> matrice = labyrinthe.getMatrice();
    string word = "";
    for(auto chemin : sausChemins){
        word += matrice[chemin.first][chemin.second];
    }
    vector<string> Mots = labyrinthe.getWordsInLab();
    for(auto mot : Mots){
        //ignorer les mots vides et les espaces
       string word1 = trim(mot);
       string word2 = trim(word);
        if(word1 == word2){
            validPath.push_back(sausChemins);
            for(auto chemin : sausChemins){
                labyrinthe.setVisted(chemin.first, chemin.second);
            }
            score += word1.size();
            sausChemins.clear();
            break;
        }
    }
}
string PlayerLabyrinthe::getSelectedMot(){
    vector<vector<char>> matrice = labyrinthe.getMatrice();
    string word = "";
    for(auto chemin : sausChemins){
        word += matrice[chemin.first][chemin.second];
    }
    return word;
}