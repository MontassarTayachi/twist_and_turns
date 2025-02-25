#include <iostream>
#include <string>
using namespace std;

class Screen5 {
public:
     Screen5(string& name) {
        // Clear screen - Be cautious with system calls
        system("cls");
        
        // Apply color to the text
        cout << "\033[38;5;197m\033[40m"; // Set text color to #FFC300, background to black
        cout << R"(
                              __                                                                      
                  ___   ___  / /_ ___   ____       __ __ ___  __ __  ____       ___  ___ _  __ _  ___ 
                 / -_) / _ \/ __// -_) / __/      / // // _ \/ // / / __/      / _ \/ _ `/ /  ' \/ -_)
                 \__/ /_//_/\__/ \__/ /_/         \_, / \___/\_,_/ /_/        /_//_/\_,_/ /_/_/_/\__/ 
                                                 /___/                                                )" << endl;

        // Reset the colors back to default
        cout << "\033[0m";

        cout << "\n\n\n";
        cout << "                      Enter your name : ";
        cin >> name;
    }
};


