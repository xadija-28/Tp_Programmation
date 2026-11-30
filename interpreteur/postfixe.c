/*
 * Fichier  : postfixe.c
 * Objectif : Convertir une expression infixée en notation postfixée.
 * Auteurs  : BA Khadidiatou, MBAYE
 */

#include "postfixe.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

#define TAILLE_PILE 256

/* Les opérateurs attendent ici que leur opérande de droite soit lu */
typedef struct
{
    char elements[TAILLE_PILE];
    int sommet;               /* indice du dernier élément empilé */
} PileOp;

typedef struct
{
    char op;
    int priorite;
} Operateur;

static const Operateur operateurs[] =
{
    { '+', 1 }, { '-', 1 }, { '*', 2 }, { '/', 2 }
};

/* Une pile neuve ne contient rien : -1, car 0 est déjà la première case */
static void initialiser(PileOp *p)
{
    p->sommet = -1;
}

static int est_vide(const PileOp *p)
{
    return p->sommet == -1;
}

/* Renvoie 0 si la pile est pleine, pour ne pas écrire hors du tableau */
static int empiler(PileOp *p, char op)
{
    if (p->sommet == TAILLE_PILE - 1)
        return 0;

    /* on avance d'abord : sommet désigne une case déjà occupée (ou -1) */
    p->sommet++;
    p->elements[p->sommet] = op;
    return 1;
}

/* Retire l'élément du sommet, ou renvoie '\0' si la pile est vide */
static char depiler(PileOp *p)
{
    if (est_vide(p))
        return '\0';

    /* on garde l'élément avant de reculer, sinon on perd son indice */
    char op = p->elements[p->sommet];
    p->sommet--;
    return op;
}

/* Regarde l'élément du sommet sans le retirer */
static char sommet(const PileOp *p)
{
    if (est_vide(p))
        return '\0';

    return p->elements[p->sommet];
}

/* Renvoie 0 si le caractère n'est pas un opérateur */
static int priorite(char op)
{
    for (size_t i = 0; i < sizeof(operateurs) / sizeof(operateurs[0]); i++)
    {
        if (operateurs[i].op == op)
            return operateurs[i].priorite;
    }
    return 0;
}

/* Note le message et renvoie 0, pour écrire « return echec(...) » */
static int echec(char *erreur, size_t taille_erreur, const char *message)
{
    if (erreur != NULL && taille_erreur > 0)
        snprintf(erreur, taille_erreur, "%s", message);
    return 0;
}

/* Ajoute un caractère en gardant toujours une place pour le '\0' */
static int ajouter(char *sortie, size_t taille, size_t *n, char c)
{
    if (*n + 1 >= taille)
        return 0;
    sortie[(*n)++] = c;
    sortie[*n] = '\0';
    return 1;
}

/* Fait passer un opérateur de la pile à la sortie, précédé d'un espace */
static int sortir(PileOp *p, char *sortie, size_t taille, size_t *n)
{
    return ajouter(sortie, taille, n, ' ') &&
           ajouter(sortie, taille, n, depiler(p));
}

int infixe_vers_postfixe(const char *infixe, char *sortie, size_t taille,
                         char *erreur, size_t taille_erreur)
{
    PileOp pile;
    size_t n = 0;
    int attend_nombre = 1;

    if (infixe == NULL || sortie == NULL || taille == 0)
        return echec(erreur, taille_erreur, "Paramètres invalides.");

    sortie[0] = '\0';
    initialiser(&pile);

    while (*infixe != '\0')
    {
        char c = *infixe;
        /* un + ou - placé là où l'on attend un nombre est un signe */
        int signe = attend_nombre && (c == '+' || c == '-') &&
                    (isdigit((unsigned char)infixe[1]) || infixe[1] == '.');

        if (isspace((unsigned char)c))
        {
            infixe++;
        }
        else if (isdigit((unsigned char)c) || c == '.' || signe)
        {
            /* strtod sert seulement à trouver où le nombre se termine */
            char *fin;
            strtod(infixe, &fin);
            if (!attend_nombre || fin == infixe)
                return echec(erreur, taille_erreur, "Nombre mal placé ou invalide.");

            if (n > 0 && !ajouter(sortie, taille, &n, ' '))
                return echec(erreur, taille_erreur, "Expression trop longue.");
            while (infixe < fin)
            {
                if (!ajouter(sortie, taille, &n, *infixe++))
                    return echec(erreur, taille_erreur, "Expression trop longue.");
            }
            attend_nombre = 0;
        }
        else if (priorite(c) > 0)
        {
            if (attend_nombre)
                return echec(erreur, taille_erreur, "Il manque un nombre.");

            /* >= et pas > : sinon 8 - 3 - 2 serait calculé 8 - (3 - 2) */
            while (!est_vide(&pile) && priorite(sommet(&pile)) >= priorite(c))
            {
                if (!sortir(&pile, sortie, taille, &n))
                    return echec(erreur, taille_erreur, "Expression trop longue.");
            }
            if (!empiler(&pile, c))
                return echec(erreur, taille_erreur, "Expression trop longue.");
            attend_nombre = 1;
            infixe++;
        }
        else if (c == '(')
        {
            /* après un nombre ou une ')', il faudrait d'abord un opérateur */
            if (!attend_nombre)
                return echec(erreur, taille_erreur, "Il manque un opérateur avant '('.");
            if (!empiler(&pile, c))
                return echec(erreur, taille_erreur, "Expression trop longue.");
            infixe++;
        }
        else if (c == ')')
        {
            if (attend_nombre)
                return echec(erreur, taille_erreur, "Il manque un nombre.");

            /* on sort tout ce qui a été empilé depuis la '(' */
            while (!est_vide(&pile) && sommet(&pile) != '(')
            {
                if (!sortir(&pile, sortie, taille, &n))
                    return echec(erreur, taille_erreur, "Expression trop longue.");
            }
            if (est_vide(&pile))
                return echec(erreur, taille_erreur, "Parenthèse ouvrante manquante.");

            /* la '(' est jetée : la notation postfixée n'en a pas besoin */
            depiler(&pile);
            infixe++;
        }
        else
        {
            return echec(erreur, taille_erreur, "Caractère non autorisé.");
        }
    }

    if (attend_nombre)
        return echec(erreur, taille_erreur, "Il manque un nombre.");

    /* les opérateurs encore en attente ont maintenant leurs deux opérandes */
    while (!est_vide(&pile))
    {
        if (sommet(&pile) == '(')
            return echec(erreur, taille_erreur, "Parenthèse fermante manquante.");
        if (!sortir(&pile, sortie, taille, &n))
            return echec(erreur, taille_erreur, "Expression trop longue.");
    }
    return 1;
}
