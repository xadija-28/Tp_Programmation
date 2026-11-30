# TP Programmation – TP3

Le code de l'interpréteur se trouve dans `interpreteur/` : il est commun aux TP3, TP4 et TP5,
qui construisent le même interpréteur étape par étape.

---

## Exercice 3.1 – Interpréteur de commandes (`interpreteur/repl.c`)

### Compilation et exécution

Un `Makefile` se trouve dans `interpreteur/`. Depuis ce dossier :

```bash
make          # compile l'interpréteur (gcc -Wall -Wextra -O2)
./interpreteur
```

| Commande | Rôle |
|---|---|
| `make` | Compile chaque `.c` en `.o`, puis les réunit dans l'exécutable `interpreteur` |
| `make run` | Compile puis lance l'interpréteur |
| `make debug` | Recompile avec `-ggdb3 -O0`, pour utiliser `gdb` |
| `make clean` | Supprime les `.o` et l'exécutable |

`make` ne recompile que ce qui a changé : un deuxième `make` sans modification répond
`Nothing to be done for 'all'`.

Les modules `lexer.c`, `parseur.c` et `evaluation.c` servent au calcul des expressions. Les autres
modules (`lambda`, `postfixe` et `symboles`) ne sont pas utilisés dans ce TP.

Sans `make`, la commande équivalente est :

```bash
gcc -Wall -Wextra -o interpreteur *.c -lm
```

### Fonctionnement

Le programme est une boucle **lecture → traitement → affichage** (en anglais *REPL*) :

1. il affiche le prompt `> ` ;
2. il lit une ligne avec `fgets`, puis enlève le `\n` final ;
3. il cherche la commande dans un tableau de structures associant chaque nom à sa fonction ; les commandes sont insensibles à la casse ;
4. si la ligne n'est pas une commande, elle est traitée comme une opération arithmétique simple par le lexer, le parseur et l'évaluateur ;
5. il recommence, jusqu'à `quit`, `quitter` ou la fin de l'entrée (Ctrl-D).

| Commande | Effet | Test utilisé |
|---|---|---|
| `echo <texte>` | Affiche `Echo: <texte>` | La fonction `traiter_echo` reçoit le texte après le nom de commande |
| `date` | Affiche la date et l'heure actuelles | La fonction `traiter_date` |
| `help`, `aide` | Affiche les commandes disponibles et leur rôle | La fonction `afficher_aide` |
| `version` | Affiche la version `1.0.0` | La fonction `afficher_version` |
| `quit`, `quitter` | Affiche `Arrêt...` et ferme l'interpréteur | La fonction `traiter_quit` |
| `A op B` | Évalue une opération entre deux nombres avec `+`, `-`, `*` ou `/` | Lexer, parseur puis évaluateur |
| Autre | Affiche un message d'erreur qui invite à vérifier l'orthographe ou la casse | Aucune commande correspondante et la ligne ne commence pas par une expression |

### Tests

```
> echo Hello World
Echo: Hello World

> echo Bonjour à tous
Echo: Bonjour à tous

> foo
Commande inconnue. Vérifiez l'orthographe ou la casse, puis tapez 'aide' pour voir les commandes.

> help
Commandes disponibles :
  echo <texte>   - Affiche le texte saisi
  date           - Affiche la date et l'heure
  help / aide    - Affiche cette aide
  version        - Affiche la version de l'interpreteur
  quit / quitter - Ferme l'interpreteur
  A op B         - Calcule A + B, A - B, A * B ou A / B

> version
Version: 1.0.0

> aide
Commandes disponibles :
  echo <texte>   - Affiche le texte saisi
  date           - Affiche la date et l'heure
  help / aide    - Affiche cette aide
  version        - Affiche la version de l'interpreteur
  quit / quitter - Ferme l'interpreteur
  A op B         - Calcule A + B, A - B, A * B ou A / B

> 2 + 3
5

> 1.2 * 4.0
4.8

> date
Date: JJ/MM/AAAA HH:MM:SS

> quitter
Arrêt...
```

La date affichée correspond à celle donnée par la commande `date` du système au même moment. La
version affichée est `1.0.0`. Les exemples de calcul illustrent aussi le support des nombres réels.

### Affichage de la date

```c
static void traiter_date(char *argument)
{
    (void)argument;
    time_t maintenant = time(NULL);
    struct tm *date = localtime(&maintenant);
    char texte_date[64];

    if (date != NULL && strftime(texte_date, sizeof(texte_date), "%d/%m/%Y %H:%M:%S", date) > 0)
        printf("Date: %s\\n", texte_date);
    else
        printf("Erreur : impossible d'obtenir la date.\\n");
}
```

- `time(NULL)` donne le nombre de secondes écoulées depuis le 1er janvier 1970 ;
- `localtime` le découpe en jour, mois, année, heure... dans le fuseau horaire local ;
- `strftime` met la date en forme, comme `printf`, sans dépasser la taille du tableau.

Ces fonctions viennent de `<time.h>`. La fonction est appelée depuis l'entrée `date` du tableau des
commandes.

### Ajout des commandes `help` et `version` et organisation des commandes

Les fonctions `afficher_aide()` et `afficher_version()` affichent respectivement la liste des
commandes et le numéro de version. Les commandes `echo`, `date`, `help`, `version` et `quit` sont
enregistrées dans un tableau de structures. Chaque structure associe le nom d'une commande à sa
fonction de traitement ; la boucle parcourt ce tableau pour trouver la fonction à appeler.

La fonction `traiter_echo()` reçoit le texte qui suit `echo` et l'affiche. La fonction
`traiter_quit()` affiche `Arrêt...` puis termine l'interpréteur. Le fichier inclut donc `<stdlib.h>`
pour utiliser `exit(EXIT_SUCCESS)`.

### Commandes en français et gestion des erreurs

`aide` et `quitter` sont des alias français de `help` et `quit`. La comparaison des noms ignore les
majuscules et minuscules, donc `AIDE` fonctionne aussi. L'écho conserve les caractères UTF-8 saisis,
par exemple les accents dans `echo Bonjour à tous`. Pour une commande inconnue, le message demande
de vérifier l'orthographe ou la casse et indique comment afficher l'aide. Les espaces au début de la
ligne sont ignorés ; les espaces séparant le nom d'une commande de son argument sont retirés, mais
les espaces à l'intérieur du texte de `echo` sont conservés.

### Calcul des expressions

Le lexer (`lexer.c`) transforme une saisie comme `1.2 * 4.0` en jetons nombre, opérateur, nombre.
Il accepte les nombres entiers, décimaux et les signes unaires, et rejette les caractères inconnus
ou les opérandes manquants. Le parseur (`parseur.c`) vérifie qu'il y a exactement deux nombres et
un opérateur. L'évaluateur (`evaluation.c`) calcule l'addition, la soustraction, la multiplication
ou la division ; il signale notamment une division par zéro. Une seule opération binaire est prise
en charge par saisie : il n'y a pas de priorité entre opérateurs ni de parenthèses.

### Difficultés rencontrées et retour

La difficulté principale a été de faire communiquer les trois étapes du calcul sans confondre une
erreur de commande avec une erreur d'expression. Nous avons aussi dû distinguer le signe d'un nombre
négatif de l'opérateur moins, puis vérifier les cas où un opérande manque ou le diviseur vaut zéro.
Les essais avec des nombres réels et des commandes françaises nous ont permis de vérifier que le
calcul et la boucle de commandes fonctionnent ensemble. L'interpréteur reste volontairement simple :
il n'évalue pas encore des expressions avec plusieurs opérations ou des parenthèses.

Pour vérifier l'ensemble des commandes depuis `interpreteur/` :

```bash
make
printf 'help\nAIDE\nversion\necho Bonjour à tous\n2 + 3\n1.2 * 4.0\n2 / 0\nfoo\nquitter\n' | ./interpreteur
```

Le test vérifie les alias et la casse, l'écho UTF-8, les calculs, la division par zéro, une commande
inconnue et la sortie. La compilation avec `make` utilise `-Wall -Wextra -O2`.

### Réponses aux questions

**1. Que se passe-t-il avec une commande inconnue ?**
Le nom n'est trouvé dans aucune entrée du tableau `commandes` : le programme affiche un message
d'erreur qui invite à vérifier l'orthographe ou la casse et à taper `aide`. Il affiche ensuite un
nouveau prompt.

**2. Comment l'interpréteur traite-t-il les espaces ?**
Le programme ignore les espaces au début de la ligne, sépare le nom de commande de son argument et
retire les espaces qui les séparent. Les noms de commandes ne sont pas sensibles aux majuscules.

| Saisie | Résultat | Raison |
|---|---|---|
| `  echo indenté` | `Echo: indenté` | Les espaces au début de la ligne sont ignorés |
| `quit ` (espace final) | Quitte l'interpréteur | Le premier espace sépare le nom et un argument ignoré par `quit` |
| `echo   plusieurs   espaces  ` | `Echo: plusieurs   espaces  ` | Les espaces entre le nom et l'argument sont retirés ; ceux dans l'argument sont conservés |
| `echo` (sans argument) | `Echo: ` | `traiter_echo` accepte l'absence d'argument |
| `ECHO maj` | `Echo: maj` | Les noms de commandes sont comparés sans tenir compte de la casse |

Le `\\n` final est retiré par `strcspn`. Les espaces présents à l'intérieur du texte de l'argument
sont conservés. Le programme ne découpe pas l'argument en mots.

**3. Que se passe-t-il avec `echo` et des arguments ?**
Le programme transmet à `traiter_echo` tout le texte après le nom de commande. Ce texte est affiché
en une seule chaîne, espaces et accents compris. Sans argument, la fonction affiche `Echo: ` vide.

**4. Comment ajouter de nouvelles commandes ?**
Il faut écrire une fonction qui traite la commande, puis ajouter une entrée `{ "nom", fonction }`
au tableau `commandes`. Pour qu'elle apparaisse dans l'aide, il faut aussi ajouter sa description à
`afficher_aide()`.

## Auto-évaluation du TP3

| Exercice | État | Remarques |
|---|---|---|
| 3.1 | réalisé | REPL, commande `date` et réponses aux questions |
| 3.2 | réalisé | Fonctions de traitement, commandes `help` et `version`, tableau de commandes |
| 3.3 | réalisé | Alias `aide` et `quitter`, casse ignorée et erreurs explicites |
| 3.4 | réalisé | Lexer, parseur et évaluateur pour une opération binaire |
