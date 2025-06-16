# Labyrinthe de Mots & GameWord

## Description du Projet
Labyrinthe de Mots et GameWord sont deux jeux de mots passionnants développés en C++ avec une interface graphique. Ces jeux combinent la résolution de casse-têtes linguistiques avec des défis stratégiques.

### Labyrinthe de Mots
Un jeu de plateau où les joueurs s'affrontent pour former des mots en reliant des lettres adjacentes. Le jeu inclut des fonctionnalités avancées comme la validation des mots, le calcul des scores, et différents thèmes visuels.

### GameWord
Un autre jeu basé sur une grille où les joueurs doivent trouver des mots spécifiques en suivant des règles prédéfinies. Ce jeu exploite des matrices réduites et des algorithmes de traitement des données pour gérer les mots et les chemins.

## Captures d'Écran

### Écran d'Accueil
![Écran d'Accueil](capture/accueil.png)

### Sélection du Mode de Jeu
![Sélection du Mode de Jeu](capture/selecter%20le%20mode%20de%20jeux.png)

### Sélection du Thème
![Sélection du Thème](capture/selecter%20le%20theme%20de%20jeux%20.png)

### Interface du Joueur
![Interface du Joueur](capture/interface%20player.png)

### Écran de Victoire
![Écran de Victoire](capture/winner%20interface.png)

## Prérequis
Pour compiler et exécuter ce projet, vous aurez besoin des éléments suivants :

- Un compilateur C++ (comme g++)
- La bibliothèque graphique SDL2
- La bibliothèque SDL2_ttf pour la gestion des polices
- La bibliothèque SDL2_image pour la gestion des images
- Un terminal ou IDE permettant d'exécuter des commandes
- Système d'exploitation : Windows, Linux ou MacOS

## Installation et Compilation

1. **Cloner le dépôt** :
   ```bash
   git clone https://github.com/MontassarTayachi/twist_and_turns.git
   cd twist_and_turns
   ```


2. **Compiler le projet** :
   ```bash
    g++ DataSelect.cpp GameLib.cpp Graph.cpp Grille.cpp Grille_data.cpp Labyrinthe.cpp MatriceReduite.cpp Player.cpp PlayerLabyrinthe.cpp -o /jeu.exe
     ```

3. **Lancer le jeu** :
   - Sur Linux/Mac :
     ```bash
     ./jeu
     ```
   - Sur Windows :
     ```
     .\jeu.exe
     ```

## Comment Jouer

1. Lancez le jeu et sélectionnez votre mode de jeu préféré
2. Choisissez un thème visuel parmi ceux disponibles
3. Suivez les instructions à l'écran pour jouer
4. Formez des mots valides pour marquer des points
5. Le joueur avec le score le plus élevé à la fin de la partie gagne


## Remerciements

- Équipe de développement
- Contributeurs
- Bibliothèques tierces utilisées
