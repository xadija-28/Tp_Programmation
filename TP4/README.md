# Auto-évaluation (TP4)

| Exercice | État (réalisé / partiel / non réalisé) | Remarques |
|----------|----------------------------------------|-----------|
| 4.1      | réalisé | Conversion infixée → postfixée : `3 + 4 * 5` → `3 4 5 * +` |
| 4.2      | réalisé | Parenthèses : `(3 + 4) * 5` → `3 4 + 5 *` ; `-(3 + 4)` n'est pas géré |
| 4.3      | réalisé | Évaluation par pile : `3 4 5 * +` → `23` |
| 4.4      | réalisé | Intégration dans `repl.c` : `> (3 + 4) * 5` affiche `35` |

Le code se trouve dans `interpreteur/`, commun aux TP3, TP4 et TP5.

## Exercice 4.1 – Conversion en notation postfixée

La fonction `infixe_vers_postfixe` (`postfixe.c`) lit l'expression de gauche à droite :

- un nombre est recopié directement dans la sortie ;
- un opérateur est empilé, après avoir dépilé vers la sortie ceux de priorité supérieure ou égale ;
- à la fin, les opérateurs restants sont dépilés vers la sortie.

La comparaison est `>=` et non `>` : à priorité égale, on calcule de gauche à droite. Avec `>`,
`8 - 3 - 2` serait calculé comme `8 - (3 - 2)`.

| Entrée | Résultat |
|---|---|
| `3 + 4 * 5` | `3 4 5 * +` |
| `8 - 3 - 2` | `8 3 - 2 -` |
| `2 * 3 + 4` | `2 3 * 4 +` |
| `8 / 4 * 2` | `8 4 / 2 *` |
| `12+34` | `12 34 +` |
| `3 * -2` | `3 -2 *` |
| `3 +` | Erreur : `Il manque un nombre.` |
| `3 4` | Erreur : `Nombre mal placé ou invalide.` |
| `abc` | Erreur : `Caractère non autorisé.` |

## Exercice 4.2 – Parenthèses

Nous avons modifié la fonction de l'exercice 4.1 :

- `(` est empilée ; sa priorité vaut 0, donc aucun opérateur ne dépile au-delà ;
- `)` dépile les opérateurs vers la sortie jusqu'à la `(`, qui est supprimée ;
- une `(` encore dans la pile à la fin n'a jamais été fermée : c'est une erreur.

| Entrée | Résultat |
|---|---|
| `(3 + 4) * 5` | `3 4 + 5 *` |
| `8 - (3 - 2)` | `8 3 2 - -` |
| `((1 + 2) * (3 - 4)) / 5` | `1 2 + 3 4 - * 5 /` |
| `(3 + 4` | Erreur : `Parenthèse fermante manquante.` |
| `3 + 4)` | Erreur : `Parenthèse ouvrante manquante.` |
| `2 (3 + 4)` | Erreur : `Il manque un opérateur avant '('.` |
| `()` | Erreur : `Il manque un nombre.` |

## Exercice 4.3 – Évaluation de l'expression postfixée

La fonction `evaluer_postfixe` (`postfixe.c`) utilise une pile de nombres :

- un nombre est empilé ;
- un opérateur dépile deux nombres, puis empile le résultat. Le premier dépilé est l'opérande de
  droite : `8 3 -` vaut `8 - 3` ;
- à la fin, il doit rester un seul nombre : le résultat.

Le calcul lui-même est fait par `evaluation_evaluer` (TP3), qui gère déjà la division par zéro.

| Entrée | Résultat |
|---|---|
| `3 4 5 * +` | `23` |
| `3 4 + 5 *` | `35` |
| `8 3 -` | `5` |
| `10 2 - 3 -` | `5` |
| `3 -2 *` | `-6` |
| `8 0 /` | Erreur : `Division par zéro impossible.` |
| `3 +` | Erreur : `Il manque un nombre.` |
| `3 4` | Erreur : `Il manque un opérateur.` |
| 257 nombres | Erreur : `Expression trop longue.` |

## Exercice 4.4 – Intégration dans l'interpréteur

Une ligne qui n'est pas une commande et commence par un chiffre, `.`, `(` ou un opérateur est traitée
comme une expression (`semble_expression`). Ensuite :

- si elle finit par un opérateur, elle est postfixée (`semble_postfixe`) et évaluée directement ;
- sinon, elle est infixée : elle est convertie en postfixée, puis évaluée.

Ce critère suffit, car une expression infixée correcte ne finit jamais par un opérateur, alors qu'un
calcul postfixé finit toujours par un opérateur. `lexer.c` et `parseur.c` (TP3) ne sont plus appelés
par `repl.c` ; `evaluation.c` l'est toujours, à travers `postfixe.c`.

| Saisie | Affichage |
|---|---|
| `3 + 4 * 5` | `23` |
| `(3 + 4) * 5` | `35` |
| `3 4 5 * +` | `23` |
| `3 4 + 5 *` | `35` |
| `1.2 * 4.0` | `4.8` |
| `8 / (3 - 3)` | `Erreur de calcul : Division par zéro impossible.` |
| `(3 + 4` | `Erreur de calcul : Parenthèse fermante manquante.` |
| `3 +` | `Erreur de calcul : Il manque un nombre.` |

Compilation et exécution, depuis `interpreteur/` :

```bash
make
./interpreteur
```

# Bibliothèques

* `<ctype.h>` : `isdigit` et `isspace`, pour reconnaître les chiffres et les espaces
* `<math.h>` : `isfinite`, pour refuser un nombre hors limites
* `<stdio.h>` : `snprintf`, pour écrire les messages d'erreur sans dépasser le tableau
* `<stdlib.h>` : `strtod`, pour lire un nombre et trouver où il se termine
* `<stddef.h>` : le type `size_t`

# Références

* Sujet du TP4 : https://github.com/johnsamuelwrites/PLP/blob/main/TP4/TP4.md
* Code du TP3 (`interpreteur/`), dont nous avons gardé les conventions (1 = succès, 0 = erreur)
* Claude (assistant IA) : utilisé pour résoudre certaines difficultés

# Difficulté

L'exercice 4.1 est le plus difficile du TP (★★★ dans le sujet) : les trois autres reposent sur lui.

Difficultés rencontrées :

* Les avertissements de compilation : les fonctions `static` de la pile étaient signalées comme
  inutilisées tant que la conversion ne les appelait pas.
* Les tests avant l'exercice 4.4 : `repl.c` n'appelait pas encore nos fonctions, il a fallu un
  programme de test séparé.

Points délicats du sujet :

* 4.1 : choisir `>=` et non `>` pour les priorités, et distinguer le signe d'un nombre négatif
  (`3 * -2`) de l'opérateur moins.
* 4.2 : détecter les parenthèses mal fermées ou mal ouvertes.
* 4.3 : respecter l'ordre des opérandes pour `-` et `/`.
* 4.4 : reconnaître si une saisie est infixée ou postfixée, sans casser les commandes du TP3.

# Commentaires

* Chaque pile contient au maximum 256 éléments ; au-delà, une erreur est renvoyée.
* `strtod` accepte aussi les écritures `1e2` et `0x10`, comme le lexer du TP3.
* Le signe `-` n'est accepté que devant un nombre : `-(3 + 4)` est refusé.
* Le programme de test a son propre `main` : il est placé hors de `interpreteur/`, car le `Makefile`
  compile tous les fichiers `.c` de ce dossier.
