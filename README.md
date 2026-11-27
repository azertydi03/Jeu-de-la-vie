# Colonies — le jeu de la vie à 2 joueurs

Projet ESME Bachelor 1 — « Le jeu de la vie n'est pas amusant ».

## Le principe

Deux colonies de cellules (joueur 1 = `X`, joueur 2 = `O`) partagent la même grille.
Les cellules vivent et meurent selon les règles de Conway. À chaque tour, les joueurs
interviennent en posant ou en détruisant des cellules pour faire grandir leur colonie.
À la fin, la plus grande colonie gagne.

## Règles du jeu

### 1. Évolution de la grille (règles de Conway)

On compte les **8 voisines** de chaque case, quelle que soit leur couleur.
Toutes les cases sont mises à jour **en même temps**.

- **Survie** : une cellule vivante avec 2 ou 3 voisines reste vivante (et garde son propriétaire).
- **Mort** : une cellule vivante avec moins de 2 ou plus de 3 voisines meurt.
- **Naissance** : une case vide avec exactement 3 voisines devient vivante.

**Règle ajoutée (la couleur)** : la cellule qui naît appartient au joueur qui possède
la **majorité** de ses 3 voisines (2 ou 3 sur 3). Il n'y a jamais d'égalité, puisqu'il y a 3 voisines.

La couleur ne change rien à la vie ou à la mort des cellules : si on ne regarde pas les couleurs,
la grille évolue exactement comme dans le jeu de la vie classique.

### 2. Déroulement d'une manche

Une manche = le tour du joueur 1 puis le tour du joueur 2.
À son tour, le joueur choisit **une** action :

| Action | Effet |
|---|---|
| 1 — Construire | Poser **3 cellules** sur des cases vides |
| 2 — Attaquer | **Détruire 1 cellule adverse**, puis poser **1 cellule** |

Après le tour de chaque joueur, la grille évolue d'**une génération**.

### 3. Fin de partie

- La partie dure **15 manches**. Le joueur qui a le plus de cellules gagne (égalité possible).
- À partir de la **manche 3**, si un joueur n'a plus aucune cellule à la fin d'une manche, la partie s'arrête
  et il perd (sauf si les deux sont à 0 : égalité).

### Conseils de stratégie

- 3 cellules isolées meurent tout de suite : il faut les poser **collées** (en L elles forment un bloc stable,
  en ligne un clignotant).
- On peut « voler » des naissances : si on a 2 cellules autour d'une case vide qui va naître, elle sera à nous.
- L'attaque sert à casser une structure adverse stable (un bloc qui perd une cellule s'effondre).

## Choix techniques

| Choix | Valeur | Raison |
|---|---|---|
| Taille de la grille | 15 lignes × 20 colonnes | Tient dans une console, assez de place pour 2 colonies |
| Bords | **Non torique** (les cases hors de la grille comptent comme mortes) | Plus simple à comprendre et à coder |
| Représentation | tableau `int grille[15][20]` : 0 = vide, 1 = joueur 1, 2 = joueur 2 | Un seul tableau suffit pour l'état et le propriétaire |
| Mise à jour | on calcule la nouvelle génération dans un 2e tableau puis on la recopie | Pour que la mise à jour soit simultanée |
| Coordonnées | ligne puis colonne, numérotées à partir de 0 (affichées autour de la grille) | |

Toutes ces valeurs sont des constantes `#define` en haut de `program.c` et peuvent être modifiées.

## Compiler et lancer

```bash
gcc -Wall -o colonies program.c
./colonies
```

## Organisation du code

Le code est dans un seul fichier `program.c`, en trois parties :

- **Logique du jeu** (aucun `printf` / `scanf`) : `initialiserGrille`, `copierGrille`, `estDansGrille`,
  `adversaire`, `compterVoisins`, `etatSuivant`, `calculerGeneration`, `compterCellules`,
  `poserCellule`, `detruireCellule`, `partieTerminee`, `determinerVainqueur`.
- **Entrées / sorties** : `viderBuffer`, `lireEntier`, `lireCase`, `afficherGrille`, `afficherScores`,
  `saisirNoms`, `demanderPose`, `demanderDestruction`, `jouerTour`, `afficherResultat`, `afficherRegles`.
- **Programme principal** : `main`.

Les logigrammes des fonctions (un PDF par fonction, nommé comme la fonction) sont dans le dossier `flows/`.
