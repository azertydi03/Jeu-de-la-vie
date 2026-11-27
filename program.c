/*
 * COLONIES - un jeu de la vie a 2 joueurs, en tour par tour
 *
 * Chaque joueur possede ses propres cellules (X ou O).
 * La grille evolue selon les regles de Conway.
 * Une cellule qui nait prend la couleur du joueur majoritaire
 * parmi ses 3 voisines.
 * Le joueur qui a le plus de cellules a la fin gagne.
 */

/* Pour Visual Studio : autorise scanf (sinon erreur C4996) */
#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>   /* pour exit() */

/* ---------- Constantes ---------- */

#define HAUTEUR 15             /* nombre de lignes de la grille */
#define LARGEUR 20             /* nombre de colonnes de la grille */

#define VIDE 0                 /* case sans cellule vivante */
#define JOUEUR1 1              /* cellule du joueur 1 */
#define JOUEUR2 2              /* cellule du joueur 2 */
#define NB_JOUEURS 2

#define NAISSANCE 3            /* voisins necessaires pour naitre */
#define SURVIE_MIN 2           /* voisins minimum pour survivre */
#define SURVIE_MAX 3           /* voisins maximum pour survivre */

#define NB_TOURS_MAX 15        /* nombre de manches de la partie */
#define TOUR_ELIMINATION 3     /* manche a partir de laquelle on peut etre elimine */
#define NB_POSES 3             /* cellules posees avec l'action 1 */
#define NB_POSES_ATTAQUE 1     /* cellules posees avec l'action 2 */

#define ACTION_POSER 1
#define ACTION_ATTAQUER 2

#define TAILLE_NOM 20
#define VRAI 1
#define FAUX 0

/* symbole affiche pour chaque etat : VIDE, JOUEUR1, JOUEUR2 */
const char SYMBOLES[NB_JOUEURS + 1] = {'.', 'X', 'O'};


/* =====================================================
 *                  LOGIQUE DU JEU
 * ===================================================== */

/* Met toutes les cases de la grille a VIDE */
void initialiserGrille(int grille[HAUTEUR][LARGEUR])
{
    int i, j;
    for (i = 0; i < HAUTEUR; i++) {
        for (j = 0; j < LARGEUR; j++) {
            grille[i][j] = VIDE;
        }
    }
}

/* Copie la grille source dans la grille destination */
void copierGrille(int source[HAUTEUR][LARGEUR], int destination[HAUTEUR][LARGEUR])
{
    int i, j;
    for (i = 0; i < HAUTEUR; i++) {
        for (j = 0; j < LARGEUR; j++) {
            destination[i][j] = source[i][j];
        }
    }
}

/* Renvoie VRAI si la case (ligne, colonne) est dans la grille */
int estDansGrille(int ligne, int colonne)
{
    return ligne >= 0 && ligne < HAUTEUR && colonne >= 0 && colonne < LARGEUR;
}

/* Renvoie le numero de l'adversaire du joueur */
int adversaire(int joueur)
{
    if (joueur == JOUEUR1) {
        return JOUEUR2;
    }
    return JOUEUR1;
}

/* Compte les voisines (parmi les 8) qui appartiennent au joueur donne */
int compterVoisins(int grille[HAUTEUR][LARGEUR], int ligne, int colonne, int joueur)
{
    int total = 0;
    int dl, dc;
    for (dl = -1; dl <= 1; dl++) {
        for (dc = -1; dc <= 1; dc++) {
            if (dl != 0 || dc != 0) {              /* on ignore la case elle-meme */
                if (estDansGrille(ligne + dl, colonne + dc)
                    && grille[ligne + dl][colonne + dc] == joueur) {
                    total++;
                }
            }
        }
    }
    return total;
}

/* Calcule ce que devient une case a la generation suivante */
int etatSuivant(int grille[HAUTEUR][LARGEUR], int ligne, int colonne)
{
    int voisinsJ1 = compterVoisins(grille, ligne, colonne, JOUEUR1);
    int voisinsJ2 = compterVoisins(grille, ligne, colonne, JOUEUR2);
    int voisins = voisinsJ1 + voisinsJ2;
    int etat = grille[ligne][colonne];

    if (etat != VIDE) {
        /* survie : la cellule garde son proprietaire */
        if (voisins >= SURVIE_MIN && voisins <= SURVIE_MAX) {
            return etat;
        }
        return VIDE;                               /* mort */
    }

    if (voisins == NAISSANCE) {
        /* naissance : 3 voisins donc pas d'egalite possible */
        if (voisinsJ1 > voisinsJ2) {
            return JOUEUR1;
        }
        return JOUEUR2;
    }
    return VIDE;
}

/* Fait evoluer toute la grille d'une generation (mise a jour simultanee) */
void calculerGeneration(int grille[HAUTEUR][LARGEUR])
{
    int nouvelle[HAUTEUR][LARGEUR];
    int i, j;
    for (i = 0; i < HAUTEUR; i++) {
        for (j = 0; j < LARGEUR; j++) {
            nouvelle[i][j] = etatSuivant(grille, i, j);
        }
    }
    copierGrille(nouvelle, grille);
}

/* Compte le nombre de cellules vivantes d'un joueur */
int compterCellules(int grille[HAUTEUR][LARGEUR], int joueur)
{
    int total = 0;
    int i, j;
    for (i = 0; i < HAUTEUR; i++) {
        for (j = 0; j < LARGEUR; j++) {
            if (grille[i][j] == joueur) {
                total++;
            }
        }
    }
    return total;
}

/* Pose une cellule du joueur sur une case vide. Renvoie VRAI si c'est fait */
int poserCellule(int grille[HAUTEUR][LARGEUR], int ligne, int colonne, int joueur)
{
    if (!estDansGrille(ligne, colonne) || grille[ligne][colonne] != VIDE) {
        return FAUX;
    }
    grille[ligne][colonne] = joueur;
    return VRAI;
}

/* Detruit une cellule de l'adversaire du joueur. Renvoie VRAI si c'est fait */
int detruireCellule(int grille[HAUTEUR][LARGEUR], int ligne, int colonne, int joueur)
{
    if (!estDansGrille(ligne, colonne) || grille[ligne][colonne] != adversaire(joueur)) {
        return FAUX;
    }
    grille[ligne][colonne] = VIDE;
    return VRAI;
}

/* Renvoie VRAI si la partie est finie apres la manche numero "manche" */
int partieTerminee(int grille[HAUTEUR][LARGEUR], int manche)
{
    if (manche >= NB_TOURS_MAX) {
        return VRAI;
    }
    if (manche >= TOUR_ELIMINATION
        && (compterCellules(grille, JOUEUR1) == 0 || compterCellules(grille, JOUEUR2) == 0)) {
        return VRAI;
    }
    return FAUX;
}

/* Renvoie le joueur gagnant, ou VIDE en cas d'egalite */
int determinerVainqueur(int grille[HAUTEUR][LARGEUR])
{
    int cellulesJ1 = compterCellules(grille, JOUEUR1);
    int cellulesJ2 = compterCellules(grille, JOUEUR2);
    if (cellulesJ1 > cellulesJ2) {
        return JOUEUR1;
    }
    if (cellulesJ2 > cellulesJ1) {
        return JOUEUR2;
    }
    return VIDE;
}


/* =====================================================
 *              ENTREES / SORTIES
 * ===================================================== */

/* Vide la fin de la ligne tapee au clavier */
void viderBuffer()
{
    int c;
    do {
        c = getchar();
    } while (c != '\n' && c != EOF);
}

/* Lit un entier entre min et max (redemande tant que c'est invalide) */
int lireEntier(int min, int max)
{
    int valeur = min;
    int lu;
    do {
        lu = scanf("%d", &valeur);
        if (lu == EOF) {                   /* clavier ferme (Ctrl+D) : on quitte */
            printf("\nFin de la saisie, partie abandonnee.\n");
            exit(0);
        }
        viderBuffer();
        if (lu != 1 || valeur < min || valeur > max) {
            printf("Saisie invalide, entrez un nombre entre %d et %d : ", min, max);
        }
    } while (lu != 1 || valeur < min || valeur > max);
    return valeur;
}

/* Demande une ligne et une colonne. Resultat : coordonnees[0] = ligne, coordonnees[1] = colonne */
void lireCase(int coordonnees[2])
{
    printf("  ligne (0-%d) : ", HAUTEUR - 1);
    coordonnees[0] = lireEntier(0, HAUTEUR - 1);
    printf("  colonne (0-%d) : ", LARGEUR - 1);
    coordonnees[1] = lireEntier(0, LARGEUR - 1);
}

/* Affiche la grille avec les numeros de lignes et de colonnes */
void afficherGrille(int grille[HAUTEUR][LARGEUR])
{
    int i, j;
    printf("\n   ");
    for (j = 0; j < LARGEUR; j++) {
        printf("%3d", j);
    }
    printf("\n");
    for (i = 0; i < HAUTEUR; i++) {
        printf("%3d", i);
        for (j = 0; j < LARGEUR; j++) {
            printf("  %c", SYMBOLES[grille[i][j]]);
        }
        printf("\n");
    }
}

/* Affiche la manche et le nombre de cellules de chaque joueur */
void afficherScores(int grille[HAUTEUR][LARGEUR], char noms[NB_JOUEURS][TAILLE_NOM], int manche)
{
    int joueur;
    printf("\nManche %d / %d\n", manche, NB_TOURS_MAX);
    for (joueur = JOUEUR1; joueur <= JOUEUR2; joueur++) {
        printf("  %s (%c) : %d cellules\n", noms[joueur - 1], SYMBOLES[joueur],
               compterCellules(grille, joueur));
    }
}

/* Demande les noms des joueurs */
void saisirNoms(char noms[NB_JOUEURS][TAILLE_NOM])
{
    int joueur;
    for (joueur = JOUEUR1; joueur <= JOUEUR2; joueur++) {
        printf("Nom du joueur %d (%c) : ", joueur, SYMBOLES[joueur]);
        scanf("%19s", noms[joueur - 1]);
        viderBuffer();
    }
}

/* Demande une case jusqu'a ce que la pose soit possible */
void demanderPose(int grille[HAUTEUR][LARGEUR], int joueur, int numero, int total)
{
    int coordonnees[2];
    int reussi;
    do {
        printf("Pose de la cellule %d / %d :\n", numero, total);
        lireCase(coordonnees);
        reussi = poserCellule(grille, coordonnees[0], coordonnees[1], joueur);
        if (!reussi) {
            printf("Cette case est deja occupee.\n");
        }
    } while (!reussi);
}

/* Demande une case adverse jusqu'a ce que la destruction soit possible */
void demanderDestruction(int grille[HAUTEUR][LARGEUR], int joueur)
{
    int coordonnees[2];
    int reussi;
    do {
        printf("Cellule adverse (%c) a detruire :\n", SYMBOLES[adversaire(joueur)]);
        lireCase(coordonnees);
        reussi = detruireCellule(grille, coordonnees[0], coordonnees[1], joueur);
        if (!reussi) {
            printf("Il n'y a pas de cellule adverse sur cette case.\n");
        }
    } while (!reussi);
}

/* Deroule le tour d'un joueur : choix de l'action puis poses */
void jouerTour(int grille[HAUTEUR][LARGEUR], char noms[NB_JOUEURS][TAILLE_NOM],
               int joueur, int manche)
{
    int action, nbPoses, k;

    afficherGrille(grille);
    afficherScores(grille, noms, manche);
    printf("\n%s (%c), choisissez votre action :\n", noms[joueur - 1], SYMBOLES[joueur]);
    printf("  %d - Poser %d cellules\n", ACTION_POSER, NB_POSES);
    printf("  %d - Detruire 1 cellule adverse puis poser %d cellule\n",
           ACTION_ATTAQUER, NB_POSES_ATTAQUE);
    printf("Votre choix : ");
    action = lireEntier(ACTION_POSER, ACTION_ATTAQUER);

    nbPoses = NB_POSES;
    if (action == ACTION_ATTAQUER) {
        nbPoses = NB_POSES_ATTAQUE;
        if (compterCellules(grille, adversaire(joueur)) > 0) {
            demanderDestruction(grille, joueur);
        } else {
            printf("L'adversaire n'a aucune cellule a detruire.\n");
        }
    }

    for (k = 1; k <= nbPoses; k++) {
        demanderPose(grille, joueur, k, nbPoses);
    }
    printf("\n>>> La grille evolue d'une generation...\n");
}

/* Affiche la grille finale et le gagnant */
void afficherResultat(int grille[HAUTEUR][LARGEUR], char noms[NB_JOUEURS][TAILLE_NOM], int manche)
{
    int vainqueur = determinerVainqueur(grille);
    printf("\n========== FIN DE LA PARTIE ==========\n");
    afficherGrille(grille);
    afficherScores(grille, noms, manche);
    if (vainqueur == VIDE) {
        printf("\nEgalite !\n");
    } else {
        printf("\n%s (%c) gagne la partie !\n", noms[vainqueur - 1], SYMBOLES[vainqueur]);
    }
}

/* Affiche les regles au debut de la partie */
void afficherRegles()
{
    printf("=========== COLONIES ===========\n");
    printf("Deux colonies de cellules s'affrontent selon les regles du jeu de la vie.\n");
    printf("- Une cellule vivante survit si elle a 2 ou 3 voisines, sinon elle meurt.\n");
    printf("- Une case vide avec exactement 3 voisines donne une naissance :\n");
    printf("  la nouvelle cellule appartient au joueur majoritaire parmi ces 3 voisines.\n");
    printf("- A son tour, chaque joueur pose %d cellules OU detruit 1 cellule adverse\n", NB_POSES);
    printf("  et pose %d cellule. Puis la grille evolue d'une generation.\n", NB_POSES_ATTAQUE);
    printf("- Apres %d manches, celui qui a le plus de cellules gagne.\n", NB_TOURS_MAX);
    printf("- A partir de la manche %d, un joueur sans cellule a perdu.\n\n", TOUR_ELIMINATION);
}


/* =====================================================
 *                 PROGRAMME PRINCIPAL
 * ===================================================== */

int main()
{
    int grille[HAUTEUR][LARGEUR];
    char noms[NB_JOUEURS][TAILLE_NOM];
    int manche = 0;
    int joueur;

    afficherRegles();
    saisirNoms(noms);
    initialiserGrille(grille);

    do {
        manche++;
        for (joueur = JOUEUR1; joueur <= JOUEUR2; joueur++) {
            jouerTour(grille, noms, joueur, manche);
            calculerGeneration(grille);
        }
    } while (!partieTerminee(grille, manche));

    afficherResultat(grille, noms, manche);
    return 0;
}
