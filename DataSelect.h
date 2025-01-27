#ifndef DATASELECT_H
#define DATASELECT_H

#include <vector>
#include <string>
using namespace std;

class DataSelect {
private:
    vector<string> SelectData; // Stocke les données sélectionnées
    vector<string> readWordsFromFile(const string &filePath); // Lecture des mots
    
    vector<string> selectWordsOptimized(const vector<string> &words, int maxLength); // Sélection optimisée
public:
    void addSelectData(string word); // Ajouter un mot à la liste
    DataSelect(int Contexte, int longeurMots); // Constructeur
    ~DataSelect(); // Destructeur
    vector<string> getSelectData(); // Récupérer les mots sélectionnés
};

#endif
