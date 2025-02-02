# Jeu de Mots : Labyrinthe et GameWord

Bienvenue dans le projet du jeu de mots ! Ce projet contient deux jeux principaux :
1. **Labyrinthe de Mots**
2. **GameWord**

## Description

### Labyrinthe de Mots
Un jeu basé sur un labyrinthe où le joueur doit parcourir une grille pour former des mots valides tout en maximisant son score. Le labyrinthe utilise des algorithmes de graphes pour la gestion des déplacements, la validation des mots, et la génération de chemins.

### GameWord
Un autre jeu basé sur une grille où les joueurs doivent trouver des mots spécifiques en suivant des règles prédéfinies. Ce jeu exploite des matrices réduites et des algorithmes de traitement des données pour gérer les mots et les chemins.

---

## Prérequis

Pour compiler et exécuter ce projet, vous aurez besoin des éléments suivants :
- **Un compilateur C++** supportant au moins la norme C++11 (par exemple, g++).
- **Système d'exploitation** : Windows, Linux ou MacOS.
- **Un terminal ou IDE** permettant d'exécuter des commandes.
- **Données du jeu** : Téléchargez les données nécessaires à partir de ce [lien Google Drive](https://drive.google.com/drive/folders/1cw_DTk6qgihNFY8EhrVJlMisJIjB32Ka?usp=drive_link) et placez-les dans le dossier `output`.

---

## Compilation

Les fichiers sources nécessaires pour chaque jeu sont fournis. Suivez les commandes ci-dessous pour compiler les jeux.

### 1. Compilation du Labyrinthe de Mots
Pour compiler le jeu **Labyrinthe de Mots**, exécutez la commande suivante dans votre terminal :

```bash
g++ .\DataSelect.cpp .\Labyrinthe.cpp .\Graph.cpp .\GameLib.cpp .\PlayerLabyrinthe.cpp -o .\output\GameLib
```

Le fichier exécutable sera généré dans le dossier `output` avec le nom **GameLib**.

---

### 2. Compilation du jeu GameWord
Pour compiler le jeu **GameWord**, exécutez la commande suivante dans votre terminal :

```bash
g++ .\DataSelect.cpp .\Graph.cpp .\GameWord.cpp .\MatriceReduite.cpp .\Grille.cpp .\Player.cpp .\Grille_data.cpp -o .\output\GameWord
```

Le fichier exécutable sera généré dans le dossier `output` avec le nom **GameWord**.

---

## Exécution

Après compilation, vous pouvez exécuter les jeux comme suit :

### 1. Exécution du Labyrinthe de Mots
```bash
.\output\GameLib
```

### 2. Exécution du jeu GameWord
```bash
.\output\GameWord
```

---

## Structure du projet

Voici un aperçu des fichiers inclus dans ce projet :

```
- DataSelect.cpp         : Gestion des données de jeu.
- Labyrinthe.cpp         : Implémentation du labyrinthe.
- Graph.cpp              : Gestion des algorithmes de graphes.
- GameLib.cpp            : Bibliothèque principale pour le Labyrinthe de Mots.
- PlayerLabyrinthe.cpp   : Gestion du joueur dans le labyrinthe.
- GameWord.cpp           : Implémentation du jeu GameWord.
- MatriceReduite.cpp     : Gestion des matrices réduites pour GameWord.
- Grille.cpp             : Gestion des grilles dans GameWord.
- Player.cpp             : Gestion des joueurs dans GameWord.
- Grille_data.cpp        : Données spécifiques pour les grilles.
- output/                : Dossier où les exécutables seront générés et où placer les données du jeu.
```

---

## Contribution

Les contributions sont les bienvenues ! Si vous souhaitez apporter des améliorations ou corriger des bugs, suivez ces étapes :
1. Forkez ce projet.
2. Créez une branche pour vos modifications (`git checkout -b feature/nom-fonctionnalite`).
3. Faites vos changements et effectuez un commit (`git commit -m "Ajout d'une nouvelle fonctionnalité"`).
4. Poussez la branche (`git push origin feature/nom-fonctionnalite`).
5. Créez une pull request.

---

## Remerciements

Merci de votre intérêt pour ce projet ! Si vous avez des questions ou des suggestions, n'hésitez pas à nous contacter.

---

## Licence

Ce projet est sous licence MIT. Veuillez consulter le fichier `LICENSE` pour plus d'informations.

