# Auto-évaluation (TP1)
| Exercice | État (réalisé / partiel / non réalisé) | Remarques |
|----------|----------------------------------------|-----------|
| 1.1      | réalisé                                | `bonjour.c` affiche le message demandé |
| 1.2      | réalisé                                | `cercle.c` calcule l'aire et le périmètre et vérifie le rayon |
| 1.3      | réalisé                                | `sizeof_types.c` mesure les tailles des types sur la machine |
| 1.4      | réalisé                                | `variables.c` présente les types et leurs limites |
| 1.5      | réalisé                                | `operateurs.c` illustre les opérations arithmétiques |
| 1.6      | réalisé                                | `boucles.c` et `boucles_while.c` dessinent le triangle avec deux méthodes |
| 1.7      | réalisé                                | `controle.c` met en pratique les conditions et les boucles |
| 1.8      | réalisé                                | `calculs.c` traite les opérateurs avec `switch` |
| 1.9      | réalisé                                | testé avec 0, 4096, 65536, 65535, 1024 |

# Auto-évaluation (TP2)
| Exercice / programme | État (réalisé / partiel / non réalisé) | Remarques |
|----------------------|----------------------------------------|-----------|
| 2.1 (erreurs.c)      | réalisé                                | dépassement conservé pour l'exercice GDB ; explications dans `README.md` |
| 2.2 (aire.c)         | réalisé                                | étapes de compilation expliquées dans `README.md` |
| 2.3 (sphere)         | réalisé                                | main.c, volume.c, surface.c, sphere.h |
| chaine.c             | réalisé                                | longueur, copie et concaténation testées |
| bd_ecole.c           | réalisé                                | testé avec 5 étudiant.e.s |
| phrases.c            | réalisé                                | testé avec test.txt : 6 occurrences sur 4 lignes |
| couleurs.c           | réalisé                                | testé avec 100 couleurs |
| 2.8 (chercher.c)     | réalisé                                | recherche sans fonction de bibliothèque, testée avec les deux exemples de l'énoncé |
| 2.9 (programmation_C.md) | réalisé                            | synthèse : GDB, chaîne de compilation, chaînes, structures et fichiers |

# Interpréteur
| Fichier | État | Remarques |
|---------|------|-----------|
| Interpréteur (TP3) | réalisé | REPL, commandes `echo`, `date`, `help`/`aide`, `version`, `quit`/`quitter` ; calcul d'une opération binaire avec lexer, parseur et évaluateur ; compte rendu et tests dans TP3/README.md |
| lambda, postfixe, symboles (.c et .h) | non réalisé | modules non utilisés dans le TP3 |

# Compilation
* Depuis la racine du dépôt : `gcc -Wall -Wextra TP1/binaire.c -o binaire`
* Avec math.h, ajouter `-lm`. Exemple : `gcc -Wall -Wextra TP2/main.c TP2/volume.c TP2/surface.c -lm -o sphere`
* Ne pas utiliser `-std=c11` pour aire.c, volume.c et surface.c : ce mode masque `M_PI`, et la compilation échoue.

# Bibliothèques
* stdio.h
* limits.h
* math.h
* string.h
* time.h (commande `date` de l'interpréteur)
* stdlib.h (`exit` de la commande `quit`)
* ctype.h, errno.h (lecture et validation des expressions arithmétiques)

# Références
* Sujet et cours de Principes des Langages de Programmation (CPE Lyon)
* Énoncé du TP3 (année 2026-2027) : https://github.com/johnsamuelwrites/PLP/blob/main/TP3/TP3.md

# Difficultés rencontrées
* Exercice 1.9 : nous avons eu du mal à comprendre pourquoi les restes des divisions par 2 arrivent à l'envers. Les garder dans un tableau permet ensuite de les afficher dans le bon ordre.
* TP3 : la partie la plus délicate a été de séparer le tokenizeur, le parseur et l'évaluation, tout en donnant des erreurs compréhensibles pour une expression incomplète ou une division par zéro.

# Commentaires
* Dans les deux exercices du triangle, une taille hors de l'intervalle 1 à 9 est redemandée. Une saisie non numérique peut toutefois bloquer la boucle, car `scanf` ne consomme pas la lettre.
* Dans `couleurs.c`, les quatre composantes sont saisies au clavier (`255 0 0 255`) et ne sont pas limitées à l'intervalle 0-255.
* Dans `bd_ecole.c`, une note non numérique garde sa valeur initiale `0.00`. Une saisie trop longue peut laisser du texte pour le champ suivant.
* Dans `phrases.c`, les occurrences qui se chevauchent ne comptent qu'une fois (`aa` dans `aaa` donne une occurrence).
* Le compte rendu du TP1 se trouve dans `TP1/README.md`.
* Le résumé et l'auto-évaluation du TP2 se trouvent dans `TP2/README.md` ; son compte rendu détaillé est dans `README.md`.
* Le détail du TP3, les exemples de tests et les limites du calculateur se trouvent dans `TP3/README.md`.
