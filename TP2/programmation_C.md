# Synthèse des approches en C (TP2)

**Auteurs :** BA Khadidiatou, MBAYE

Ce rapport rassemble ce que nous avons appris pendant le TP2, en quatre thèmes :

1. le débogage avec GDB ;
2. la chaîne de compilation avec `gcc` ;
3. la manipulation des chaînes de caractères ;
4. les structures de données et la recherche dans les fichiers.

Pour chaque thème, nous donnons la méthode suivie, les points importants, les erreurs à éviter et
le programme du TP qui l'illustre. Le détail de chaque exercice se trouve dans le [compte rendu du TP2](../README.md).

---

## 1. Débogage avec GDB

### Deux outils complémentaires

| Outil | Moment | Ce qu'il trouve |
|---|---|---|
| `gcc -Wall -Wextra` | **Avant** l'exécution | Code suspect : types mélangés, variables inutilisées, oubli de `return`... |
| `gdb` | **Pendant** l'exécution | Valeur réelle des variables, ligne où le programme plante, pile d'appels |

Notre méthode : **d'abord les avertissements, ensuite le débogueur.** Un avertissement coûte une
seconde à lire et pointe souvent directement vers le bug.

### Méthode avec GDB

```bash
gcc -ggdb3 -Wall -Wextra erreurs.c -o erreurs   # -ggdb3 : garde les noms de variables et les numéros de ligne
gdb ./erreurs
```

| Commande | Rôle |
|---|---|
| `run` (`r`) | Lance le programme |
| `backtrace` (`bt`) | Montre la pile d'appels après un plantage : *où* le programme s'est arrêté |
| `break fichier.c:ligne` | Pose un point d'arrêt (**avant** `run`) |
| `print var` (`p`) | Affiche une variable ou une expression, par exemple `p sizeof(tableau)` |
| `p tableau[0]@5` | Affiche 5 cases d'un tableau |
| `next` (`n`) / `step` (`s`) | Avance d'une ligne, sans ou avec entrée dans les fonctions |
| `continue` (`c`) | Continue jusqu'au prochain point d'arrêt |
| `quit` | Quitte GDB |

La démarche suivie : **reproduire** le plantage (`r`), **localiser** l'endroit (`bt`),
**s'arrêter avant** (`break`), puis **observer** les variables (`p`) jusqu'à trouver la valeur fausse.

### Exemple du TP : `erreurs.c`

```c
int tableau[100];
for (int compteur = 0; compteur < sizeof(tableau); compteur++)
```

- `p sizeof(tableau)` affiche **400** : `sizeof` donne une taille en **octets** (100 × 4), et non
  un nombre de cases.
- La boucle écrit hors du tableau. Le **canari** placé par gcc sur la pile est écrasé, et le programme
  s'arrête avec `*** stack smashing detected ***`.
- `gcc -Wall -Wextra` signalait déjà le problème : `comparison of integer expressions of different
  signedness: 'int' and 'long unsigned int'`.

Correction :

```c
for (size_t compteur = 0; compteur < sizeof(tableau) / sizeof(tableau[0]); compteur++)
```

### À retenir

- Un dépassement de tableau **ne plante pas forcément tout de suite** : l'erreur apparaît plus loin
  (ici au `return`). `bt` montre où l'erreur est *détectée*, pas toujours où elle est *commise*.
- Sans `-g` / `-ggdb3`, GDB ne connaît ni les noms de variables ni les lignes du code source.
- Le nombre d'éléments d'un tableau s'obtient avec `sizeof(t) / sizeof(t[0])`, et un indice se range
  dans un `size_t`.

---

## 2. Chaîne de compilation avec `gcc`

### Les quatre étapes

`gcc aire.c -o aire` enchaîne en réalité quatre étapes, que l'on peut lancer une par une :

```
aire.c ──(-E)──> aire.i ──(-S)──> aire.s ──(-c)──> aire.o ──(liens)──> aire
 source     préprocesseur    compilation      assemblage       édition de liens
```

| Étape | Commande | Résultat | Ce que nous avons observé |
|---|---|---|---|
| Préprocesseur | `gcc -E aire.c -o aire.i` | Code C « développé » | 20 lignes → ~2 240 lignes : les `#include` sont recopiés, `M_PI` est remplacé par sa valeur, les commentaires disparaissent |
| Compilation | `gcc -O2 -S aire.i -o aire.s` | Assembleur x86-64 | Avec `-O2`, l'aire du rayon constant 5.0 est calculée **à la compilation** |
| Assemblage | `gcc -c aire.s -o aire.o` | Fichier objet binaire | `nm aire.o` : `printf` est marquée `U` (non définie) |
| Édition de liens | `gcc aire.o -lm -o aire` | Exécutable | `printf` est reliée à la bibliothèque C (`libc`) |

### Compilation séparée (programme `sphere`)

Le programme est découpé en `sphere.h` (prototypes), `volume.c`, `surface.c` et `main.c`.

```bash
gcc -O3 -c main.c    -o main.o
gcc -O3 -c volume.c  -o volume.o
gcc -O3 -c surface.c -o surface.o
gcc main.o volume.o surface.o -lm -o sphere
```

- Chaque `.c` est compilé **seul** : il ne connaît les autres fonctions que par leur prototype dans
  `sphere.h`. La garde `#ifndef SPHERE_H` évite une double inclusion.
- Chaque `.o` contient des « trous » (symboles `U` dans `nm`) que l'**édition de liens** comble.
- Si l'on modifie seulement `volume.c`, il suffit de recompiler `volume.o` puis de refaire l'édition
  de liens. Si l'on modifie `sphere.h`, il faut tout recompiler. C'est ce que `make` automatise.

### Options utiles

| Option | Rôle |
|---|---|
| `-Wall -Wextra` | Active les avertissements (à utiliser tout le temps) |
| `-g` / `-ggdb3` | Ajoute les informations de débogage pour GDB |
| `-O2`, `-O3` | Optimise le code produit |
| `-E`, `-S`, `-c` | Arrête après le préprocesseur, la compilation ou l'assemblage |
| `-lm` | Lie la bibliothèque mathématique (`pow`, `sqrt`...) |
| `-o nom` | Nom du fichier produit |

### À retenir

- Le message d'erreur indique l'étape qui échoue. Une **erreur de compilation** vient du code d'un
  seul fichier. `undefined reference to ...` est une **erreur d'édition de liens** : il manque un `.o`
  ou une bibliothèque (`-lm` pour `pow`).
- `-lm` n'est utile que si l'on **appelle** une fonction de `libm`. `M_PI` est une macro remplacée
  par le préprocesseur, elle n'en a pas besoin.
- Avec `-std=c11`, `M_PI` n'est plus définie : nous compilons donc sans cette option.

---

## 3. Manipulation des chaînes de caractères

### Ce qu'est une chaîne en C

Une chaîne est un **tableau de `char` terminé par `'\0'`**. Il n'y a pas de type « chaîne » :
toutes les fonctions parcourent le tableau jusqu'au `'\0'`. D'où trois règles :

1. le tableau doit avoir **une case de plus** que le texte, pour le `'\0'` ;
2. on ne peut **ni affecter** (`t = "texte"`) **ni comparer** (`t1 == t2`) deux tableaux :
   on utilise `strcpy` et `strcmp` ;
3. c'est au programmeur de vérifier que le tableau de destination est **assez grand**.

### Fonctions utilisées dans le TP

| Fonction | Rôle | Programme |
|---|---|---|
| `fgets(t, taille, flux)` | Lit une ligne, espaces compris, sans dépasser `taille` | tous |
| `strcspn(t, "\n")` | Position du `'\n'` laissé par `fgets`, pour l'enlever | `chaine.c`, `phrases.c` |
| `strlen(t)` | Longueur, sans compter le `'\0'` | `chaine.c` |
| `strcpy(dest, src)` | Copie une chaîne | `chaine.c`, `bd_ecole.c` |
| `strcat(dest, src)` | Ajoute `src` à la fin de `dest` | `chaine.c` |
| `strstr(t, motif)` | Cherche un motif dans une chaîne | `phrases.c` |
| `sscanf(t, "%f", &x)` | Extrait un nombre d'une ligne déjà lue | `bd_ecole.c` |

### La saisie : `fgets` plutôt que `scanf`

```c
fgets(texte, sizeof(texte), stdin);
texte[strcspn(texte, "\n")] = '\0';   /* on enlève le retour à la ligne */
```

- `scanf("%s")` s'arrête au premier espace et ne limite pas le nombre de caractères écrits.
- `fgets` garde le `'\n'` : sans l'enlever, `"chat\n"` n'est jamais égal à `"chat"`.
- Pour un nombre : `fgets` puis `sscanf`. Avec `scanf` seul, le `'\n'` reste en attente et le
  `fgets` suivant lit une ligne vide.

### Sans bibliothèque (`chercher.c`)

Pour l'exercice 2.8, nous avons réécrit la comparaison sans `strcmp` :

```c
while (phrase1[i] != '\0' && phrase1[i] == phrase2[i])
    i++;
return phrase1[i] == phrase2[i];   /* vrai seulement si les deux chaînes finissent ensemble */
```

Le dernier test est indispensable : sans lui, `"Il fait"` serait considérée comme égale à
`"Il fait beau dehors."`. Cet exercice montre ce que font réellement les fonctions de `string.h` :
une boucle sur les caractères jusqu'au `'\0'`.

### À retenir

- `concat` est déclaré avec 200 cases pour recevoir deux chaînes de 100 : `strcat` ne vérifie rien.
- Un caractère accentué (UTF-8) occupe **2 octets** : `strlen("ça")` vaut 3.
- Les fonctions `strncpy`, `strncat` ou `snprintf` limitent la taille copiée et sont plus sûres.

---

## 4. Structures de données et recherche dans les fichiers

### Les structures

Une `struct` regroupe des données de types différents qui décrivent **une même chose** :

```c
struct etudiant {
    char nom[TAILLE_NOM];
    char prenom[TAILLE_NOM];
    char adresse[TAILLE_ADR];
    float notes[NB_NOTES];
};

struct etudiant etudiants[NB_ETUDIANTS];   /* tableau de structures */
```

| Programme | Structure | Ce que nous en avons retenu |
|---|---|---|
| `bd_ecole.c` | `struct etudiant` (texte + notes) | Un tableau de structures remplace 4 tableaux parallèles. Les champs texte se remplissent avec `strcpy`. |
| `couleurs.c` | `Couleur` (rouge, vert, bleu, alpha) | Une fonction `sontIdentiques` compare deux structures, car `==` ne fonctionne pas sur des `struct`. |

Bonnes pratiques suivies :

- les tailles sont dans des `#define` (`NB_ETUDIANTS`, `TAILLE_NOM`...) : une seule ligne à modifier ;
- les données sont **initialisées** avant usage (`"Inconnu"`, `0.0`) ;
- l'affichage d'un élément est confié à une fonction (`afficher_etudiant`).

### Recherche dans un tableau

| Programme | Méthode |
|---|---|
| `couleurs.c` | Pour chaque case, on vérifie si la même couleur existe **avant** elle. Si non, on compte ses occurrences dans tout le tableau. Chaque couleur distincte est ainsi affichée une seule fois. |
| `chercher.c` | Recherche **séquentielle** : on compare à chaque phrase et on s'arrête à la première égalité (`for (...; i < NB_PHRASES && !trouvee; ...)`). |

Ces deux recherches parcourent le tableau case par case. C'est simple et suffisant pour 10 ou
100 éléments. Pour de grands volumes, un tableau trié (recherche dichotomique) serait plus rapide.

### Recherche dans un fichier (`phrases.c`)

```c
FILE *fichier = fopen(nom_fichier, "r");
if (fichier == NULL) { /* fichier absent : on s'arrête proprement */ }

while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
    numero_ligne++;
    /* compter les occurrences avec strstr */
}
fclose(fichier);
```

1. **Ouvrir** avec `fopen` et **tester `NULL`** : sinon le programme plante sur un fichier absent.
2. **Lire ligne par ligne** avec `fgets`, ce qui permet de numéroter les lignes.
3. **Chercher** avec `strstr`, puis **reprendre après** l'occurrence trouvée
   (`position + strlen(phrase)`). Sinon `strstr` retrouve toujours la même et la boucle ne s'arrête pas.
4. **Fermer** le fichier avec `fclose`.

Avec `test.txt` et la phrase `chat`, le programme trouve 6 occurrences sur 4 lignes.

### À retenir

- Une phrase vide doit être refusée : elle serait « trouvée » partout et le comptage ne finirait pas.
- Les occurrences qui se chevauchent ne comptent qu'une fois (`aa` dans `aaa` : 1).
- Une ligne de plus de 1023 caractères est lue en plusieurs morceaux par `fgets`.

---

## 5. Liens entre les quatre thèmes

Les quatre thèmes se rejoignent sur un même point : **le C ne vérifie presque rien à notre place.**

| Risque | Où nous l'avons rencontré | Ce qui nous protège |
|---|---|---|
| Dépasser un tableau | `erreurs.c`, `strcat` dans `chaine.c` | Calculer les tailles avec `sizeof`, prévoir le `'\0'`, utiliser `fgets` |
| Mélanger octets et nombre d'éléments | `sizeof(tableau)` dans `erreurs.c` | `sizeof(t) / sizeof(t[0])`, avertissements de `gcc` |
| Ressource absente | `fopen` dans `phrases.c` | Tester la valeur de retour (`NULL`) |
| Saisie inattendue | notes dans `bd_ecole.c`, couleurs dans `couleurs.c` | `fgets` + `sscanf`, message d'erreur |
| Fonction ou bibliothèque introuvable | `pow` dans `volume.c` | Comprendre l'édition de liens, ajouter `-lm` |

Notre démarche de travail à la fin du TP :

1. **Écrire** le code en petites fonctions, avec les tailles dans des `#define` ;
2. **Compiler** avec `gcc -Wall -Wextra -ggdb3` et corriger **tous** les avertissements ;
3. **Tester** avec des cas normaux et des cas limites (chaîne vide, fichier absent, saisie trop longue) ;
4. **Déboguer** avec GDB (`bt`, `break`, `print`) quand le comportement reste faux ;
5. **Découper** le programme en plusieurs fichiers quand il grandit, et ne recompiler que ce qui change.

---

## Références

- Sujet du TP2 : https://github.com/johnsamuelwrites/PLP/blob/main/TP2/TP2.md
- Manuels : `man gcc`, `man 3 string`, `man 3 fgets`, `man 3 fopen`, `man nm`
- Documentation de GDB : https://sourceware.org/gdb/documentation/
