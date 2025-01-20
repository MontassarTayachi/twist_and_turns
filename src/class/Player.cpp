#include <string>
#include <iostream>
#include "Grille.cpp"
class Player {
private:
    std::string name;
    int score;
    Grille grille;
    int Win;
    int position;
    int classement;
public:
    // Constructor
    Player(const std::string& playerName, int playerScore,Grille gril ) : name(playerName), score(playerScore),gril(grille) {}

    // Getters
    std::string getName() const {
        return name;
    }

    int getScore() const {
        return score;
    }

    // Setters
    void setName(const std::string& playerName) {
        name = playerName;
    }

    void setScore(int playerScore) {
        score = playerScore;
    }

    // Other member functions
    void displayInfo() const {
        std::cout << "Player Name: " << name << ", Score: " << score << std::endl;
    }
};