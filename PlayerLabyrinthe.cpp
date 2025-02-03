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
std::vector<std::pair<int, int>> extractSubVector(const std::vector<std::pair<int, int>>& vec, size_t startIndex) {
    if (startIndex >= vec.size()) {
        return {}; // Retourner un vecteur vide si l'indice est hors limites
    }
    return std::vector<std::pair<int, int>>(vec.begin() + startIndex, vec.end());
}

void PlayerLabyrinthe::afficherIndice() {
    score -= 5;
    std::vector<std::vector<std::pair<int, int>>> validChemins = labyrinthe.getValidChemins();
    std::vector<std::vector<std::pair<int, int>>> MotsPath = labyrinthe.getCheminMots();
    std::pair<int, int> lastPosition  ;
    if(sausChemins.size() > 1){
        lastPosition = sausChemins[0];
    }
    else if (validPath.size() > 0){
        lastPosition = validPath.back().back();
    }
    else{
        lastPosition = labyrinthe.getStartPoint();
    }
    // Cas où la position actuelle est le point de départ
    if (lastPosition == labyrinthe.getStartPoint()&& sausChemins.size() == 1) {
        labyrinthe.ClearIndice();
            labyrinthe.setIndice(validChemins[0][1].first, validChemins[0][1].second);
        return;
    }

    // Recherche de la première occurrence de la position actuelle dans les chemins valides
    bool found = false;
    std::vector<std::pair<int, int>> cheminIndice;

    for (const auto& chemin : validChemins) {
        for (size_t j = 0; j < chemin.size(); j++) {
            if (chemin[j] == lastPosition) {
                
                    cheminIndice = extractSubVector(chemin, j);
                
                found = true;
                break;
            }
        }
        if (found) break;
    }

    // Si non trouvé, rechercher dans les chemins de mots
    if (!found) {
        for (const auto& chemin : MotsPath) {
            for (size_t j = 0; j < chemin.size(); j++) {
                if (chemin[j] == lastPosition) {
                    cheminIndice = extractSubVector(chemin, j);
                found = true;
                break;
                }
            }
            if (found) break;
        }
    }

    if (found) {
        labyrinthe.ClearIndice();
        size_t i = 0;

       if(sausChemins.empty()){
        if(cheminIndice.size() > 1){
            labyrinthe.setIndice(cheminIndice[1].first, cheminIndice[1].second);
        }
       }
       else{
             while (i < cheminIndice.size() && i < sausChemins.size() && cheminIndice[i] == sausChemins[i]) {
            i++;
                }
          if(i < cheminIndice.size()){
            labyrinthe.setIndice(cheminIndice[i].first, cheminIndice[i].second);
          }      
       }
    }
}