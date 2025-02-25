#include <iostream>
#include <string>
using namespace std;

class Screen9 {
public:
     Screen9(int isWin, int ScoreToReturn ) {
        // Clear screen - Be cautious with system calls
        system("cls");
        
        if (isWin==1){
        cout << "\033[38;5;197m\033[40m"; // Set text color torgb(233, 188, 41), background to black
        cout << R"(                      .__        
            ___.__. ____  __ __  __  _  _|__| ____  
           <   |  |/  _ \|  |  \ \ \/ \/ /  |/    \ 
            \___  (  <_> )  |  /  \     /|  |   |  \
            / ____|\____/|____/    \/\_/ |__|___|  /
            \/                                   \/ )" << endl;

        // Reset the colors back to default
        cout << "\033[0m";}
        else{
        cout << "\033[31m\033[40m"; // Set text color to red, background to black
        cout << R"(
                              .__                       
         ___.__. ____  __ __  |  |   ____  ______ ____  
        <   |  |/  _ \|  |  \ |  |  /  _ \/  ___// __ \ 
         \___  (  <_> )  |  / |  |_(  <_> )___ \\  ___/ 
         / ____|\____/|____/  |____/\____/____  >\___  >
         \/                                   \/     \/ 
        )";
        cout << "\033[0m";
    }
        cout << "\n\n\n";
        cout << "                      Your Score is : " << ScoreToReturn << endl;
        int x;
        cin >> x;
       
    }
};


