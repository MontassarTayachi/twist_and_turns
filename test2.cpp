#include "DataSelect.h"
#include <iostream>
using namespace std;

int main() {
    cout << "Sélectionnez un thème :" << endl;
    cout << "1. Actors_Theme" << endl;
    cout << "2. Countries_Theme" << endl;
    cout << "3. Famous_Monuments_Theme" << endl;
    cout << "4. Films_Theme" << endl;
    cout << "5. Football_Players_Theme" << endl;
    cout << "6. Nature_Theme" << endl;
    cout << "7. Singers_Theme" << endl;
    cout << "8. Space_Theme" << endl;
    cout << "9. Technology_Theme" << endl;

    cout << "Entrez le contexte : ";
    int Contexte;
    cin >> Contexte;

    cout << "Entrez la longueur maximale des mots : ";
    int longeurMots;
    cin >> longeurMots;

    // Créer un objet DataSelect
    DataSelect data(Contexte, longeurMots);
    vector<string> mots = data.getSelectData();

    // Afficher les mots sélectionnés
    cout << "Mots sélectionnés :" << endl;
    for (const auto &mot : mots) {
        cout << mot << endl;
    }

    return 0;
}
