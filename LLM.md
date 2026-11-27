# Utilisation de LLM

## Modèle utilisé

- **Claude Opus 5.5** (Anthropic), via l'application Claude (claude.ai).

## Documents de contexte fournis

- Le sujet du projet en PDF (`projet.pdf` : « Le jeu de la vie n'est pas amusant »).

## Prompts clés

1. « tu peux me résoudre ça stp ? » + le sujet en PDF
   → génération d'une première version du jeu (`program.c`), du `README.md` et de ce fichier.

2. « Tu peux me faire les logigrammes sur pdf stp » puis « fait des lignes droites stp »
   → génération des logigrammes de chaque fonction (dossier `flows/`), à partir de `program.c`.
3. « Je veux bien le scénario pour l'oral du code » → scénario de démonstration et répartition
   de l'explication du code entre les membres du groupe.

## Vérification du code généré

- Relecture du code pour vérifier les contraintes du sujet : pas de `struct`, pas de pointeurs,
  pas de `malloc`, un seul fichier, pas de librairie externe (uniquement `stdio.h` et `stdlib.h`
  pour `exit`), constantes en `#define`.
- Tests à la main : pose de cellules, destruction, saisies invalides, formes connues
  (bloc stable, clignotant) pour vérifier que les règles de Conway sont respectées.

<!-- À compléter : ce que vous avez modifié vous-mêmes après la génération. -->
