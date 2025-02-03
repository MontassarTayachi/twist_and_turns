#ifndef DATASELECT_H
#define DATASELECT_H

#include <vector>
#include <string>

class DataSelect {
private:
    std::vector<std::string> SelectData; // Stocke les données sélectionnées
    std::vector<std::string> readWordsFromFile(const std::string &filePath); // Lecture des mots
    std::vector<std::string> selectWordsOptimized(const std::vector<std::string> &words, int maxLength); // Sélection optimisée

public:
    void addSelectData(std::string word); // Ajouter un mot à la liste
    DataSelect(int Contexte, int longeurMots); // Constructeur
    ~DataSelect(); // Destructeur
    std::vector<std::string> getSelectData(); // Récupérer les mots sélectionnés
};

#endif
