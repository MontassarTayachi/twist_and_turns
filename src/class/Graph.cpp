#include <vector>
#include <iostream>
#include <string>
using namespace std;
class Graph {
private:
    vector<vector<int>> adjMatrix;
    vector<vector<int>> MatriceGrille;
    int numVertices;

public:
    Graph( vector<vector<char>> Grille){
        numVertices = 0;
        MatriceGrille = vector<vector<int>>(Grille.size(), vector<int>(Grille[0].size(), -1));
        for(int i = 0; i < Grille.size(); i++){
            for(int j = 0; j < Grille[i].size(); j++){
                if(Grille[i][j] != '-'){
                    MatriceGrille[i][j] = numVertices;
                    numVertices++;
                }
            }
        }
        adjMatrix = vector<vector<int>>(numVertices, vector<int>(numVertices, 0));
        for (int i =0 ;i<MatriceGrille.size();i++){
            for (int j =0 ;j<MatriceGrille[i].size();j++){
             if(MatriceGrille[i][j] != -1){
                    if(i-1>=0 ){
                        if(MatriceGrille[i-1][j] != -1){
                            adjMatrix[MatriceGrille[i][j]][MatriceGrille[i-1][j]] = 1;
                        }
                        if (j-1>=0){
                            if(MatriceGrille[i-1][j-1] != -1){
                                adjMatrix[MatriceGrille[i][j]][MatriceGrille[i-1][j-1]] = 1;
                            }
                        }
                        if (j+1<MatriceGrille[i].size()){
                            if(MatriceGrille[i-1][j+1] != -1){
                                adjMatrix[MatriceGrille[i][j]][MatriceGrille[i-1][j+1]] = 1;
                            }
                        }
                    }
                    if(i+1<MatriceGrille.size()){
                        if(MatriceGrille[i+1][j] != -1){
                            adjMatrix[MatriceGrille[i][j]][MatriceGrille[i+1][j]] = 1;
                        }
                        if (j-1>=0){
                            if(MatriceGrille[i+1][j-1] != -1){
                                adjMatrix[MatriceGrille[i][j]][MatriceGrille[i+1][j-1]] = 1;
                            }
                        }
                        if (j+1<MatriceGrille[i].size()){
                            if(MatriceGrille[i+1][j+1] != -1){
                                adjMatrix[MatriceGrille[i][j]][MatriceGrille[i+1][j+1]] = 1;
                            }
                        }
                    }
                    if(j-1>=0){
                        if(MatriceGrille[i][j-1] != -1){
                            adjMatrix[MatriceGrille[i][j]][MatriceGrille[i][j-1]] = 1;
                        }
                    }
                    if(j+1<MatriceGrille[i].size()){
                        if(MatriceGrille[i][j+1] != -1){
                            adjMatrix[MatriceGrille[i][j]][MatriceGrille[i][j+1]] = 1;
                        }
                    }
             }
        }}
       
    }
    void diplays(){
        for(int i = 0; i < MatriceGrille.size(); i++){
            for(int j = 0; j < MatriceGrille[i].size(); j++){
                cout << MatriceGrille[i][j] << " ";
            }
            cout << endl;
        }
        cout << endl;
        for (int i = 0; i < numVertices; i++) {
            for (int j = 0; j < numVertices; j++) {
                cout << adjMatrix[i][j] << " ";
            }
            cout << endl;
        }
    }
    bool isEdge(int v1, int v2) {
        return adjMatrix[v1][v2] == 1;
    }
    bool isAPath(string path) {
        for( int i = 0; i < path.size() - 1; i++) {
            if(!isEdge(path[i] - '0', path[i + 1] - '0')) {
                return false;
            }
        }
        return true;
    }  
};