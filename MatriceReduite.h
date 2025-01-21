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

    bool estValide(int x, int y, int taille);
    void construireMatrice();
    void reduireMatrice();

public:
    MatriceReduite(const string &mot);
    void afficherMatrice() const;
    void afficherPoints() const;
    void getMatrice(vector<vector<char>> &matrice);
    void getPointDepart(pair<int, int> &point_depart);
    void getPointArrivee(pair<int, int> &point_arrivee);
};

#endif // MATRICE_REDUITE_H