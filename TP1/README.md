# Compte rendu – TP1

Ce premier TP nous a fait pratiquer les bases du C : afficher du texte, lire une valeur,
manipuler des types et utiliser des boucles. Les sources sont dans `TP1/`.

## Auto-évaluation

| Exercice | État | Ce qui a été fait |
|---|---|---|
| 1.1 | Réalisé | `bonjour.c` affiche « Bonjour le Monde! ». |
| 1.2 | Réalisé | `cercle.c` lit le rayon et affiche l'aire et le périmètre. |
| 1.3 | Réalisé | `sizeof_types.c` affiche les tailles des types demandés. |
| 1.4 | Réalisé | `variables.c` initialise et affiche les types signés, non signés et réels. |
| 1.5 | Réalisé | `operateurs.c` illustre les opérations arithmétiques et les comparaisons. |
| 1.6 | Réalisé | `boucles.c` et `boucles_while.c` affichent le triangle avec deux styles de boucles. |
| 1.7 | Réalisé | `controle.c` parcourt les nombres avec `for`, `while` et `do...while`. |
| 1.8 | Réalisé | `calculs.c` traite les opérations arithmétiques et bit à bit avec `switch`. |
| 1.9 | Réalisé | `binaire.c` convertit les entiers positifs testés en binaire. |

## Compilation et essais

Depuis `TP1/`, on peut compiler chaque exercice séparément :

```bash
gcc -Wall -Wextra -o bonjour bonjour.c
./bonjour

gcc -Wall -Wextra -o cercle cercle.c
./cercle
```

`bonjour` affiche :

```text
Bonjour le Monde!
```

Avec un rayon de `5`, `cercle` affiche une aire de `78.54` et un périmètre de `31.42`.
La saisie d'un texte ou d'un rayon négatif est refusée.

Les autres fichiers se compilent de la même façon, en remplaçant le nom du programme et du fichier
source. Par exemple :

```bash
gcc -Wall -Wextra -o binaire binaire.c
./binaire
```

Le nombre à convertir est fixé dans `binaire.c`; les valeurs essayées étaient `0`, `4096`,
`65536`, `65535` et `1024`. Pour le triangle, une taille de `5` produit :

```text
*
* *
* # *
* # # *
* * * * *
```

Les tailles affichées par `sizeof_types.c` dépendent de la machine, ce qui est normal : le programme
les mesure au lieu de supposer qu'elles sont identiques partout.

## Bibliothèques et références

- `<stdio.h>` : saisie et affichage avec `scanf`, `printf` et `fprintf`.
- `<limits.h>` : valeurs maximales des types entiers dans `variables.c`.
- Énoncé du TP1 (2026-2027) :
  [github.com/johnsamuelwrites/PLP/TP1/TP1.md](https://github.com/johnsamuelwrites/PLP/blob/main/TP1/TP1.md).
- Cours de Principes des langages de programmation, CPE Lyon.

## Difficultés et limites rencontrées

Le point qui nous a demandé le plus de réflexion est la conversion binaire : les divisions par deux
donnent les bits en partant de la droite. Il faut donc les garder dans un tableau avant de les
afficher dans l'ordre inverse. Le cas `0` demande aussi un traitement à part, car la boucle de
division ne s'exécute pas.

Pour le triangle, il faut distinguer les bords de l'intérieur et penser à redémarrer le compteur de
colonnes à chaque nouvelle ligne. Nous avons ajouté une vérification pour demander une taille entre
1 et 9. Si l'utilisateur tape une lettre au lieu d'un nombre, les versions avec `scanf` ne récupèrent
pas correctement la saisie et peuvent redemander indéfiniment.

Enfin, `binaire.c` traite les nombres positifs ou nuls ; les nombres négatifs ne sont pas pris en
charge. C'est une limite assumée de cet exercice.
