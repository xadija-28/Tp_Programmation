# Auto-évaluation (TP4)

| Exercice | État (réalisé / partiel / non réalisé) | Remarques |
|----------|----------------------------------------|-----------|
| 4.1      | réalisé | Conversion infixée → postfixée : `3 + 4 * 5` → `3 4 5 * +` |
| 4.2      | réalisé | Parenthèses : `(3 + 4) * 5` → `3 4 + 5 *` ; `-(3 + 4)` n'est pas géré |
| 4.3      | non réalisé | |
| 4.4      | non réalisé | |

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

# Bibliothèques

* `<ctype.h>` : `isdigit` et `isspace`, pour reconnaître les chiffres et les espaces
* `<stdio.h>` : `snprintf`, pour écrire les messages d'erreur sans dépasser le tableau
* `<stdlib.h>` : `strtod`, pour trouver la fin d'un nombre
* `<stddef.h>` : le type `size_t`

# Références

* Sujet du TP4 : https://github.com/johnsamuelwrites/PLP/blob/main/TP4/TP4.md
* Code du TP3 (`interpreteur/`), dont nous avons gardé les conventions (1 = succès, 0 = erreur)
* Claude (assistant IA) : aide à l'écriture du code, aux tests et à la rédaction de ce fichier

# Difficulté

* Supprimer les avertissements : les fonctions `static` de la pile étaient signalées comme inutilisées
  tant que la conversion ne les appelait pas.
* Distinguer le signe d'un nombre négatif (`3 * -2`) de l'opérateur moins.

# Commentaires

* La pile contient au maximum 256 éléments ; au-delà, une erreur est renvoyée.
* `strtod` accepte aussi les écritures `1e2` et `0x10`, comme le lexer du TP3.
* Le signe `-` n'est accepté que devant un nombre : `-(3 + 4)` est refusé.
* Le programme de test a son propre `main` : il est placé hors de `interpreteur/`, car le `Makefile`
  compile tous les fichiers `.c` de ce dossier.
