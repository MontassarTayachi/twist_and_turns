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
        if(newPos == labyrinthe.getEndPoint()){
            return;
        }
        // Vérification pour le retour en arrière
        if (position != labyrinthe.getStartPoint() && 
            !sausChemins.empty() && sausChemins.size() > 1 && sausChemins[sausChemins.size() - 2] == newPos) {
            
            graph.setUnVisted(graph.getsommet(position.first, position.second));
            labyrinthe.setRetour(position.first, position.second);
            sausChemins.pop_back();
            position = newPos;
            score -= 1;
            return;
        }
          if (position != labyrinthe.getStartPoint() && 
            !validPath.empty() && newPos == validPath.back().back() &&
            sausChemins.size()==1) {
            sausChemins.clear();
            for (const auto& chemin : validPath.back()) {
                sausChemins.push_back(chemin);
                labyrinthe.setEnVisite(chemin.first, chemin.second);
                score -= 1;
            }
            graph.setUnVisted(graph.getsommet(position.first, position.second));
            labyrinthe.setRetour(position.first, position.second);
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
        score += 1;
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
      nbIndice(0),
      classement(0),
      graph(labyrinthe.getMatrice()) { // Passe la matrice du labyrinthe au graphe
    position = labyrinthe.getStartPoint();
    sausChemins.push_back(position);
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
        if(chemin==labyrinthe.getStartPoint()){
            continue;
        }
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
            nbIndice = 0;
            if( graph.isEdge(graph.getsommet(position.first, position.second), graph.getsommet(labyrinthe.getEndPoint().first, labyrinthe.getEndPoint().second))){
               vector<vector<pair<int, int>>> validChemins = labyrinthe.getValidChemins();
               int ln = validChemins[0].size();
               int lnpath = 0;
                    for(auto chemin : validChemins){
                        lnpath += chemin.size();
                    }
                score+=50-(lnpath+1-ln);
                Win = 1;
            }
            break;
        }
    }
}
string PlayerLabyrinthe::getSelectedMot(){
    vector<vector<char>> matrice = labyrinthe.getMatrice();
    string word = "";
    for(auto chemin : sausChemins){
        if(chemin==labyrinthe.getStartPoint()){
            continue;
        }
        word += matrice[chemin.first][chemin.second];
    }
    return word;
}
 void PlayerLabyrinthe::afficherIndice() {
    nbIndice++;
    int Indice = nbIndice; // Nombre de cases à afficher comme indice
    vector<vector<pair<int, int>>> validChemins = labyrinthe.getValidChemins();
    vector<vector<pair<int, int>>> MotsPath = labyrinthe.getCheminMots();
    pair<int, int> lastPosition = sausChemins.empty() ? labyrinthe.getStartPoint() : sausChemins.back();

    // Fonction lambda pour trouver un chemin contenant la position actuelle
    auto findPath = [&](const vector<vector<pair<int, int>>>& paths) -> vector<pair<int, int>> {
        for (const auto& chemin : paths) {
            for (size_t i = 0; i < chemin.size(); i++) {
                if (chemin[i] == lastPosition) {
                    // Retourner le chemin à partir de cette position
                    return vector<pair<int, int>>(chemin.begin() + i, chemin.end());
                }
            }
        }
        return {}; // Aucun chemin trouvé
    };

    // Chercher un chemin valide ou des mots
    vector<pair<int, int>> pathToReveal = validPath.empty() ? findPath(validChemins) : findPath(MotsPath);

    if (pathToReveal.empty() && !validChemins.empty()) {
        // Si aucun chemin trouvé, prendre le premier chemin valide par défaut
        pathToReveal = validChemins[0];
    }

    int revealedCount = 0; // Compteur pour limiter les indices affichés

    // Révéler les indices jusqu'à la limite
    for (int i = 1; i < pathToReveal.size() && revealedCount < Indice; i++) {
        pair<int, int> next = pathToReveal[i];
        // Vérifier si la case a déjà été visitée
        if (find(sausChemins.begin(), sausChemins.end(), next) == sausChemins.end()) {
            labyrinthe.setIndice(next.first, next.second);
            revealedCount++;
        }
    }
}
