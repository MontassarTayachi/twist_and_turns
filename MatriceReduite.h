#ifndef MATRICE_REDUITE_H
#define MATRICE_REDUITE_H

#include <iostream>
#include <vector>
#include <string>

using namespace std;

class MatriceReduite {
private:
    vector<vector<char>> matrice;
    pair<int, int> point_depart;
    pair<int, int> point_arrivee;
    string mot;
    vector<int> listPoint;
    vector<pair<int, int>> listSommet;
    bool shema_difficulte;
    vector<string> mots;

    bool estValide(int x, int y, int taille);
    void construireMatrice();
    void reduireMatrice();
    bool canPlaceWord(const vector<vector<char>> &grid, const string &word, int row, int col, int dr, int dc);
    void placeWord(vector<vector<char>> &grid, const string &word, int row, int col, int dr, int dc);
    bool solveWordPlacement(vector<string> &words, vector<vector<char>> &grid, pair<int, int> &startPoint, pair<int, int> &endPoint);
  public:
    MatriceReduite(const  vector<string> &mots, bool shema_difficulte);
    const vector<pair<int, int>>& getListSommet() const;
    void afficherMatrice() const;
    void afficherPoints() const;
    void getMatrice(vector<vector<char>> &matrice);
    void getPointDepart(pair<int, int> &point_depart);
    void getPointArrivee(pair<int, int> &point_arrivee);
    void afficherListeSommet() const;
};

#endif // MATRICE_REDUITE_H