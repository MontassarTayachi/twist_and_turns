#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <vector>
#include <algorithm>
#include <random>
#include "Grille.cpp"
#include "Graph.cpp"
struct donne {
    std::string nom;
    std::string indice1;
    std::string indice2;
    std::string indice3;
};

class Grille_data {
private:
    donne* mots;
    int Contexte;
    int Nb_mots;

public:
    Grille_data(int Contexte, int Nb_mots);
    ~Grille_data();
    void loadWordsFromCSV(const std::string& filename, int numWordsToSelect);
    void displaySelectedWords() const;
    donne* getmots() const;
    int getNb_mots() const;
};

donne* Grille_data::getmots() const {
    return mots;
}

int Grille_data::getNb_mots() const { // Corrected function with Grille_data:: prefix
    return Nb_mots;
}

Grille_data::Grille_data(int Contexte, int Nb_mots) : Contexte(Contexte), Nb_mots(Nb_mots) {
    mots = new donne[Nb_mots]; // Allocate memory for mots
    switch (Contexte) {
        case 1:
            loadWordsFromCSV("football_players.csv", Nb_mots);
            break;
        case 2:
            loadWordsFromCSV("international_actors.csv", Nb_mots);
            break;
        case 3:
            loadWordsFromCSV("international_singers.csv", Nb_mots);
            break;
        default:
            std::cerr << "Invalid context. Defaulting to Football Players." << std::endl;
            loadWordsFromCSV("football_players.csv", Nb_mots);
            break;
    }
}

Grille_data::~Grille_data() {
    delete[] mots; // Free allocated memory
}

void Grille_data::loadWordsFromCSV(const std::string& filename, int numWordsToSelect) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Unable to open the file " << filename << std::endl;
        return;
    }

    std::vector<donne> allWords;
    std::string line;
    while (std::getline(file, line)) {
        std::istringstream ss(line);
        donne entry;
        if (std::getline(ss, entry.nom, ',') &&
            std::getline(ss, entry.indice1, ',') &&
            std::getline(ss, entry.indice2, ',') &&
            std::getline(ss, entry.indice3)) {
            allWords.push_back(entry);
        }
    }

    file.close();

    if (numWordsToSelect > allWords.size()) {
        std::cerr << "Error: Not enough words in the file to select " << numWordsToSelect << " words." << std::endl;
        return;
    }

    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(allWords.begin(), allWords.end(), g);

    for (int i = 0; i < numWordsToSelect; i++) {
        mots[i] = allWords[i];
    }
}

void Grille_data::displaySelectedWords() const {
    for (int i = 0; i < Nb_mots; i++) {
        std::cout << "Nom: " << mots[i].nom
                  << ", Indice 1: " << mots[i].indice1
                  << ", Indice 2: " << mots[i].indice2
                  << ", Indice 3: " << mots[i].indice3 << std::endl;
    }
}

int main() {
    int Contexte;
    int nb_mots;

    std::cout << "Entrez le contexte: \n1. Football Players\n2. International Actors\n3. International Singers\n";
    std::cin >> Contexte;

    if (Contexte < 1 || Contexte > 3) {
        std::cerr << "Invalid context selected. Exiting." << std::endl;
        return 1;
    }

    std::cout << "Entrez le nombre de mots: ";
    std::cin >> nb_mots;

    if (nb_mots <= 0) {
        std::cerr << "Invalid number of words. Exiting." << std::endl;
        return 1;
    }

    Grille_data data(Contexte, nb_mots);
    data.displaySelectedWords();
    std::string chaines;
    donne* mots = data.getmots();
    for (int i = 0; i < data.getNb_mots(); i++) {
        chaines += mots[i].nom;
    }
      int Difficulte ;
        std::cout << "Entrez la difficulté: ";
        std::cin >> Difficulte;
        Grille myGrille(Difficulte,chaines);
        myGrille.afficherPoints();
        myGrille.displayGrille();
        std :: cout << std :: endl;
        Graph myGraph(myGrille.getGrille());
        myGraph.diplays();
        int choix1;
        int choix2;
        std :: cout << "Entrez le premier mot: ";
        std :: cin >> choix1;
        std :: cout << "Entrez le deuxieme mot: ";
        std :: cin >> choix2;
        if(myGraph.isEdge(choix1,choix2)){
            std :: cout << "Il y a un chemin entre les deux mots" << std :: endl;
       
        }else{
            std :: cout << "Il n'y a pas de chemin entre les deux mots" << std :: endl;
        }
        std :: string path;
        std :: cout << "Entrez le chemin: ";
        std :: cin >> path;
        if(myGraph.isAPath(path)){
            std :: cout << "Le chemin est valide" << std :: endl;
        }else{
            std :: cout << "Le chemin n'est pas valide" << std :: endl;
        }

    return 0;
}
