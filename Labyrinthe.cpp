#include <iostream>
#include <vector>
#include <stack>
#include <cstdlib>
#include <ctime>
#include <vector>
#include <queue>
#include <climits>
#include "Graph.h"
#include "DataSelect.h"
#include <algorithm>
#include "Labyrinthe.h"
using namespace std;

void Labyrinthe::printMaze() {
    for (int y = 0; y < maze.size(); ++y) {
        for (int x = 0; x < maze[0].size(); ++x) {
            if (maze[y][x] == WALL) {
                std::cout << "-"; // Mur
            } else if (maze[y][x] == START) {
                std::cout << "S "; // Point de départ
            } else if (maze[y][x] == END) {
                std::cout << "E "; // Point d'arrivée
            } else {
                std::cout << "  ";
            }
        }
        std::cout << std::endl;
    }
}
bool Labyrinthe::isValid(int x, int y) {
    return x >= 0 && x < maze.size() && y >= 0 && y < maze[0].size();
}
void Labyrinthe::DealateRandemWall(int nb){
    for (int i = 0; i < nb; i++) {
        int x = rand() % maze.size();
        int y = rand() % maze[0].size();
        if (maze[y][x] == WALL) {
            maze[y][x] = PATH;
        }
        else {
            i--;
        }
       
    }
}

void Labyrinthe::generateMaze(int startX, int startY) {
    std::stack<std::pair<int, int>> stack;
    stack.push({startX, startY});
    maze[startY][startX] = PATH;

    while (!stack.empty()) {
        int x = stack.top().first;
        int y = stack.top().second;
        std::vector<std::pair<int, int>> neighbors;

        // Voisins possibles
        if (isValid(x + 2, y) && maze[y][x + 2] == WALL) neighbors.push_back({x + 2, y});
        if (isValid(x - 2, y) && maze[y][x - 2] == WALL) neighbors.push_back({x - 2, y});
        if (isValid(x, y + 2) && maze[y + 2][x] == WALL) neighbors.push_back({x, y + 2});
        if (isValid(x, y - 2) && maze[y - 2][x] == WALL) neighbors.push_back({x, y - 2});

        if (!neighbors.empty()) {
            int randomIndex = rand() % neighbors.size();
            int nx = neighbors[randomIndex].first;
            int ny = neighbors[randomIndex].second;

            maze[ny][nx] = PATH;
            maze[(ny + y) / 2][(nx + x) / 2] = PATH;

            stack.push({nx, ny});
        } else {
            stack.pop();
        }
    }
}
vector<int> Labyrinthe::dijkstra(vector<vector<int>> &adjMatrix, int start, int end) {
    int n = adjMatrix.size();
    vector<int> dist(n, INT_MAX); // Distance minimale depuis le sommet de départ
    vector<int> prev(n, -1);     // Pour reconstruire le chemin
    vector<bool> visited(n, false);

    dist[start] = 0;
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq; // Min-heap
    pq.push({0, start});

    while (!pq.empty()) {
        int u = pq.top().second;
        pq.pop();

        if (visited[u]) continue;
        visited[u] = true;

        for (int v = 0; v < n; ++v) {
            if (adjMatrix[u][v] > 0 && !visited[v]) {
                int newDist = dist[u] + adjMatrix[u][v];
                if (newDist < dist[v]) {
                    dist[v] = newDist;
                    prev[v] = u;
                    pq.push({newDist, v});
                }
            }
        }
    }

    // Construire le chemin depuis `prev`
    vector<int> path;
    if (dist[end] == INT_MAX) return path; // Pas de chemin trouvé

    for (int at = end; at != -1; at = prev[at]) {
        path.push_back(at);
    }
    reverse(path.begin(), path.end());
    return path;
}

// Fonction pour supprimer les sommets intermédiaires du chemin dans la matrice d'adjacence
void Labyrinthe::removePath(vector<vector<int>> &adjMatrix, const vector<int> &path) {
    for (size_t i = 1; i < path.size() - 1; ++i) { // Ignorer le départ et l'arrivée
        int u = path[i];
        for (int v = 0; v < adjMatrix.size(); ++v) {
            adjMatrix[u][v] = 0;
            adjMatrix[v][u] = 0;
        }
    }
}

  vector<vector<int>> Labyrinthe::findAllPathsDijkstra(vector<vector<int>> &adjMatrix, int start, int end) {
    vector<vector<int>> allPaths;

    while (true) {
        vector<int> path = dijkstra(adjMatrix, start, end);
        if (path.empty()) break; // Aucun chemin trouvé, on arrête
        allPaths.push_back(path);
        removePath(adjMatrix, path); // Supprimer les sommets intermédiaires du chemin
    }

    // Afficher tous les chemins trouvés
     return allPaths;
}
int Labyrinthe::findFarthestVertex(const std::vector<std::vector<int>>& adjMatrix, int start) {
    int n = adjMatrix.size();                  // Nombre de sommets dans le graphe
    std::vector<int> dist(n, INT_MAX);         // Distances initialisées à l'infini
    std::vector<bool> visited(n, false);      // Indique si un sommet a été visité
    std::queue<int> q;                         // File pour le BFS

    dist[start] = 0;                           // Distance au sommet de départ est 0
    q.push(start);                             // Ajouter le sommet de départ à la file

    while (!q.empty()) {
        int u = q.front();                     // Extraire le sommet de la file
        q.pop();
        visited[u] = true;                     // Marquer comme visité

        for (int v = 0; v < n; ++v) {
            if (adjMatrix[u][v] > 0 && !visited[v]) {  // Vérifier les voisins
                if (dist[u] + adjMatrix[u][v] < dist[v]) {
                    dist[v] = dist[u] + adjMatrix[u][v];  // Mettre à jour la distance
                    q.push(v);                            // Ajouter à la file
                }
            }
        }
    }

    // Trouver le sommet avec la distance maximale
    int farthestVertex = start;
    int maxDistance = 0;

    for (int i = 0; i < n; ++i) {
        if (dist[i] != INT_MAX && dist[i] > maxDistance) {
            maxDistance = dist[i];
            farthestVertex = i;
        }
    }

    return farthestVertex; // Retourner le sommet le plus éloigné
}
Labyrinthe::Labyrinthe(int width, int height,int contexte) : width(width), height(height) {
    int WIDTH = width;
    int HEIGHT = height;
    maze = vector<vector<Cell>>(height, vector<Cell>(width, WALL));
   srand(time(0));

    // Générer le labyrinthe à partir du point de départ (1, 1)
    generateMaze(1, 1);

    // Définir le point de départ (en haut à gauche)
    maze[1][1] = START;
    maze[1][2] = PATH;
    maze[2][1] = PATH;
    maze[2][2] = PATH;
    DealateRandemWall(20);
    // Définir le point d'arrivée (en bas à droite)
    maze[HEIGHT - 2][WIDTH - 2] = END;

    vector<vector<char>> matrice(HEIGHT, vector<char>(WIDTH, '-'));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (maze[i][j] == WALL) {
                matrice[i][j] = '-';
            }
             else if (maze[i][j] == START) {
                matrice[i][j] = 'S';
            } else if (maze[i][j] == END) {
                matrice[i][j] = 'E';
            }
             else {
                matrice[i][j] = ' ';
            }
        }
    }
    Graph myGraph(matrice);
    pair<int, int> start ;
    pair<int, int> end ;
    for(int i = 0; i < HEIGHT; i++){
        for(int j = 0; j < WIDTH; j++){
            if(maze[i][j] == START){
                start = {i,j};
            }
            if(maze[i][j] == END){
                end = {i,j};
            }
        }
    }
   int somemetstart= myGraph.getsommet(start.first,start.second);
    int sommetend = myGraph.getsommet(end.first,end.second);
    this->startPoint = start;
    this->endPoint = end;
    vector<vector<int>> adjMatrix = myGraph.getAdjMatrix();
    vector<vector<int>> allpaths = findAllPathsDijkstra(adjMatrix, somemetstart, sommetend);
    //print all paths
    vector<vector<char>> MatriceCopie = matrice;
    for (const auto &path : allpaths) {
        vector <pair<int, int>> validCheminsToAdd;
        DataSelect myDataSelect(contexte, path.size()-2);
        vector<string> words = myDataSelect.getSelectData();
        string word  ;
        for(string w : words){
            wordsInLab.push_back(w);
            word += w;
        }
        validCheminsToAdd.push_back(myGraph.getij(somemetstart));
        for (size_t i = 1; i < path.size()-1; ++i) {
           pair<int, int> ij = myGraph.getij(path[i]);
           validCheminsToAdd.push_back(ij);
             MatriceCopie[ij.first][ij.second] = '-';
             matrice[ij.first][ij.second] = word[i-1];                 
        }
        validCheminsToAdd.push_back(myGraph.getij(sommetend));
        validChemins.push_back(validCheminsToAdd);
    }
    MatriceCopie[start.first][start.second] = '-';
    MatriceCopie[end.first][end.second] = '-';

    
    while (true)
    {
        Graph newGraph(MatriceCopie);
        vector<vector<int>> newadjMatrix = newGraph.getAdjMatrix();
        if(newadjMatrix.size() == 0){
            break;
        }
     
        int SommetStart=0;
        int sommetArriver = findFarthestVertex(newadjMatrix, SommetStart);
        vector<int> path = dijkstra(newadjMatrix, SommetStart, sommetArriver);
        if (path.empty()) break; // Aucun chemin trouvé, on arrête      
        DataSelect myDataSelect(contexte, path.size());
        vector<string> words = myDataSelect.getSelectData();
        string word  ;
        for(string w : words){
            wordsInLab.push_back(w);
            word += w;
        }
        vector <pair<int, int>> CheminMotsToAdd;
        for(int i = 0; i < path.size(); i++){
            pair<int, int> ij = newGraph.getij(path[i]);
            CheminMotsToAdd.push_back(ij);
            MatriceCopie[ij.first][ij.second] = '-';
            matrice[ij.first][ij.second] = word[i];
        }
        CheminMots.push_back(CheminMotsToAdd);
    }
    this->matrice = matrice;
}
Labyrinthe::~Labyrinthe() {
}
void Labyrinthe::printWordsInLab(){
    cout << "Words in the labyrinth:" << wordsInLab.size()<<endl;
   int i = 1;
    for(string w : wordsInLab){
        if (w == " ") 
        cout<< i <<" : "<<"$" <<endl;
        else
        cout << i <<" : "<< w << endl;
        i++; 
    }
}
void Labyrinthe::printValidChemins(){
    cout << "Valid paths:" << validChemins.size()<<endl;
    for(auto chemin : validChemins){
        for(auto pair : chemin){
            cout << "(" << pair.first << "," << pair.second << ")";
        }
        cout << endl;
    }
}
void Labyrinthe::printCheminMots(){
    cout << "Paths of words:" << CheminMots.size()<<endl;
    for(auto chemin : CheminMots){
        for(auto pair : chemin){
            cout << "(" << pair.first << "," << pair.second << ")";
        }
        cout << endl;
    }
}
void setBackgrounds(const string& color) {
    if (color == "red") {
        cout << "\033[41m"; // Rouge
    } else if (color == "blue") {
        cout << "\033[44m"; // Bleu
    } else if (color == "white") {
        cout << "\033[47m\033[30m";// Blanc
    } else if (color == "black") {
        cout << "\033[40m"; // Noir (par défaut)
    }else if (color == "green") {
        cout << "\033[42m";} // Vert
        else if (color == "yellow") {
        cout << "\033[43m";} // Jaune
        else if (color == "cyan") {
        cout << "\033[46m";} // Cyan
        else if (color == "magenta") {
        cout << "\033[45m";} // Magenta
        else if (color == "gray") {
        cout << "\033[100m";} // Gris
        else if (color == "lightgray") {
        cout << "\033[47m";} // Gris clair
        else if (color == "lightred") {
        cout << "\033[101m";} // Rouge clair
        else if (color == "lightgreen") {
        cout << "\033[102m";} // Vert clair
        else if (color == "lightyellow") {
        cout << "\033[103m";} // Jaune clair
        else if (color == "lightblue") {
        cout << "\033[104m";} // Bleu clair
        else if (color == "lightmagenta") {
        cout << "\033[105m";} // Magenta clair
        else if (color == "lightcyan") {
        cout << "\033[106m";} // Cyan clair
    }

// Fonction pour réinitialiser la couleur
void resetColors() {
    cout << "\033[0m";
}
void Labyrinthe::afficherMatrice() {
    cout<<"\n" << endl;
        for (size_t i = 0; i < maze.size(); i++) {
            cout << "    "; // Deux espaces pour l'alignement
            for (size_t j = 0; j < maze[i].size(); j++) {
                if (maze[i][j] == WALL) {
                    setBackgrounds("magenta"); // Mur (fond noir)
                    cout << "   ";           // Deux espaces pour une cellule
                } else if (maze[i][j] == PATH) {
                    setBackgrounds("white"); // Chemin (fond blanc)
                    cout <<" "<< matrice[i][j]<<" ";           // Deux espaces pour une cellule
                } else if (maze[i][j] == START) {
                    setBackgrounds("blue");  // Départ (fond bleu)
                    cout << " A ";           // Afficher "A" pour le départ
                } else if (maze[i][j] == END) {
                    setBackgrounds("red");   // Arrivée (fond rouge)
                    cout << " "<<matrice[i][j]<<" ";           // Afficher "Z" pour l'arrivée
                } 
                else if (maze[i][j] == VISITED) {
                    setBackgrounds("blue"); // Visité (fond vert)
                    cout << " " <<matrice[i][j]<<" ";          // Deux espaces pour une cellule
                } 
                else if (maze[i][j] == ENCOUR) {
                    setBackgrounds("green"); // En visite (fond jaune)
                    cout << " " <<matrice[i][j]<<" ";           // Deux espaces pour une cellule
                }
                else if (maze[i][j] == INDICE) {
                    setBackgrounds("yellow"); // En visite (fond jaune)
                    cout << " " <<matrice[i][j]<<" ";           // Deux espaces pour une cellule
                }
            }
            resetColors(); // Réinitialiser la couleur après chaque ligne
            cout << endl; // Passer à la ligne suivante
        }
        resetColors(); // Réinitialiser la couleur
    }

void Labyrinthe::setVisted(int x, int y) {
    maze[x][y] = VISITED;
}
void Labyrinthe::setUnVisted(int x, int y) {
    maze[x][y] = PATH;
}
void Labyrinthe::setEnVisite(int x, int y) {
    maze[x][y] = ENCOUR;
}
void Labyrinthe::setRetour(int x, int y) {
    maze[x][y] = PATH;
}
void Labyrinthe::setIndice(int x, int y) {
    maze[x][y] = INDICE;
}
void Labyrinthe::ClearIndice(){
    for (size_t i = 0; i < maze.size(); i++) {
        for (size_t j = 0; j < maze[i].size(); j++) {
            if (maze[i][j] == INDICE) {
                maze[i][j] = PATH;
            }
        }
    }
}