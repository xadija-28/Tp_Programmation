# Compte rendu – TP2

Les programmes du TP2 se trouvent dans ce dossier. Le compte rendu détaillé, avec les explications,
les exemples et les résultats, est dans [le README principal du dépôt](../README.md).

## Auto-évaluation

| Exercice | État | Fichier ou résultat |
|---|---|---|
| 2.1 | Réalisé | `erreurs.c` et débogage avec GDB ; le dépassement est conservé comme exemple pédagogique. |
| 2.2 | Réalisé | `aire.c` et observation des étapes de compilation. |
| 2.3 | Réalisé | `main.c`, `volume.c`, `surface.c` et `sphere.h`. |
| 2.4 | Réalisé | `chaine.c` : longueur, copie et concaténation. |
| 2.5 | Réalisé | `bd_ecole.c` : saisie et affichage de cinq étudiant.e.s. |
| 2.6 | Réalisé | `phrases.c` : recherche et comptage dans un fichier. |
| 2.7 | Réalisé | `couleurs.c` : couleurs distinctes et occurrences. |
| 2.8 | Réalisé | `chercher.c` : recherche sans fonction de comparaison de chaîne. |
| 2.9 | Réalisé | `programmation_C.md` : synthèse des notions du TP. |

## Bibliothèques et références

Les programmes utilisent notamment `<stdio.h>` pour les entrées-sorties, `<string.h>` pour les
chaînes, `<math.h>` pour les calculs, et `<limits.h>` dans l'exercice sur les types. La compilation
du programme `sphere` nécessite `-lm` pour l'édition de liens.

- Énoncé du TP2 (2026-2027) :
  [github.com/johnsamuelwrites/PLP/TP2/TP2.md](https://github.com/johnsamuelwrites/PLP/blob/main/TP2/TP2.md).
- Documentation de GDB : [sourceware.org/gdb](https://sourceware.org/gdb/documentation/).
- Cours de Principes des langages de programmation, CPE Lyon.

## Difficultés et remarques

Dans `erreurs.c`, le dépassement de tableau est volontaire : il sert à observer le diagnostic de
GDB et l'avertissement de GCC, et ne doit pas être pris comme un exemple à reproduire dans un
programme normal. Pour `phrases.c`, les occurrences qui se chevauchent ne sont comptées qu'une fois.
Dans `bd_ecole.c`, si un nom ou une adresse dépasse la taille prévue, le surplus peut être
interprété comme le champ suivant ; les notes invalides gardent leur valeur initiale. Ces limites
sont détaillées dans le compte rendu complet.
