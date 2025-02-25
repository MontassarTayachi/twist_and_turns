#include <iostream>
#include <string>
using namespace std;

class Screen8 {
public:
     Screen8(int& nb_mots) {
        // Clear screen - Be cautious with system calls
        system("cls");
        
        // Apply color to the text
        cout << "\033[38;5;197m\033[40m"; // Set text color to #FFC300, background to black
        cout << R"(
                                    ___.                          _____                          .___      
                  ____  __ __  _____\_ |__   ___________    _____/ ____\ __  _  _____________  __| _/______
                 /    \|  |  \/     \| __ \_/ __ \_  __ \  /  _ \   __\  \ \/ \/ /  _ \_  __ \/ __ |/  ___/
                |   |  \  |  /  Y Y  \ \_\ \  ___/|  | \/ (  <_> )  |     \     (  <_> )  | \/ /_/ |\___ \ 
                |___|  /____/|__|_|  /___  /\___  >__|     \____/|__|      \/\_/ \____/|__|  \____ /____  >
                     \/            \/    \/     \/                                                \/    \/)" << endl;

        // Reset the colors back to default
        cout << "\033[0m";

        cout << "\n\n\n";
        cout << "                      Enter number of words : ";
        cin >> nb_mots;
    }
};


