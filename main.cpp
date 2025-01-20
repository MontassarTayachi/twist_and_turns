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
        Grille myGrille2(Difficulte,chaines);
        Grille myGrille3(Difficulte,chaines);
        myGrille2.afficherPoints();
        myGrille.displayGrille();
        std :: cout << std :: endl;
        myGrille2.afficherPoints();
        myGrille2.displayGrille();
        std :: cout << std :: endl;
        myGrille3.afficherPoints();
        myGrille3.displayGrille();

   

    return 0;
}
