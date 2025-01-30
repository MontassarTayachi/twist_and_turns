#include "Player.h"
#include <iostream>
#include <iostream>
#include <vector>
#include <stack>
#include <cstdlib>
#include <ctime>
// Constructeur
Player::Player(const string& playerName, Grille gril, Graph graph1, Grille_data donne)
        : name(playerName), grille(gril), graph(graph1), data(donne), score(0), Win(0) { 
        position = grille.getPointDepart();
        numero_mot = 0;  
        nb_indice = 0;
        sausChemins.push_back(position);
    }
bool Player::setWin() {
        if (position == grille.getPointArrivee()) {
            Win = 1;
            return true;
        }
        return false;
    }   
int Player::getScore() const {
        return score;
    }
void Player::move(int deltaX, int deltaY) {
    int newX = position.first + deltaX;
    int newY = position.second + deltaY;

    if (grille.isValid(newX, newY)) {
        pair<int, int> newPos = {newX, newY};
        // Vérification pour le retour en arrière
        if (position != grille.getPointDepart() && 
            !sausChemins.empty() && sausChemins.size() > 1 && sausChemins[sausChemins.size() - 2] == newPos) {
            
            graph.setUnVisted(graph.getsommet(position.first, position.second));
            grille.setRetour(position.first, position.second);
            sausChemins.pop_back();
            position = newPos;
            score -= 1;
            return;
        }
          if (position != grille.getPointDepart() && !validPath.empty() && newPos == validPath.back().back() &&
            sausChemins.size()==1) {
            sausChemins.clear();
            numero_mot--;
            nb_indice = 0;
            for (const auto& chemin : validPath.back()) {
                sausChemins.push_back(chemin);
                grille.setEnVisite(chemin.first, chemin.second);
                score -= 1;
            }
            graph.setUnVisted(graph.getsommet(position.first, position.second));
            grille.setRetour(position.first, position.second);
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
        grille.setEnVisite(position.first, position.second);
        score += 1;
    }
}  
void Player::moveUp() {
    move(-1, 0);
}
void Player::moveDown() {
    move(1, 0);
}
void Player::moveLeft() {
    move(0, -1);
}
void Player::moveRight() {
    move(0, 1);
}
void Player::moveUpRight() {
    move(-1, 1);
}
void Player::moveUpLeft() {
    move(-1, -1);
}
void Player::moveDownRight() {
    move(1, 1);
}
void Player::moveDownLeft() {
    move(1, -1);
}
void Player::ValidPathMot() {
    vector<donne> mots = data.getMots();
    string selectmot;
    for (pair<int, int> chemin : sausChemins) {
        vector<vector<char>> grille = this->grille.getGrille();
        selectmot += grille[chemin.first][chemin.second];
    }
    if (selectmot == mots[numero_mot].nom) {
        validPath.push_back(sausChemins);
        score += selectmot.size()*10;
        numero_mot++;
        nb_indice = 0;
        for(int i = 0; i < sausChemins.size(); i++) {
            this->grille.setVisted(sausChemins[i].first, sausChemins[i].second);
        }
        if(sausChemins.back() == grille.getPointArrivee()) {
            Win = 1;
        }
        sausChemins.clear();       
    } 
}
 string Player::getIndice(){
    vector<donne> mots = data.getMots();
    nb_indice++;
    switch (nb_indice) {
            case 1:
                score -= 5;
                return mots[numero_mot].indice1;
            case 2:
                score -= 10;
                return mots[numero_mot].indice2;
            case 3:
                score -= 15;
                return mots[numero_mot].indice3;
            default:
                return "Tous les indices pour ce mot ont été utilisés.";
        }
 }
   string Player::getSelectedMot(){
    vector<vector<char>> grille = this->grille.getGrille();
    string selectmot;
    for (pair<int, int> chemin : sausChemins) {
        selectmot += grille[chemin.first][chemin.second];
    }
    return selectmot;
   }
// Fin de la classe Player