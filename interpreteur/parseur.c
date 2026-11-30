/*
 * Fichier  : parseur.c
 * Objectif : Vérifier les jetons et construire une opération binaire.
 * Auteurs  : BA Khadidiatou, MBAYE
 */

#include "parseur.h"

#include <stdio.h>

static void definir_erreur(char *erreur, size_t taille_erreur, const char *message)
{
    if (erreur != NULL && taille_erreur > 0)
        snprintf(erreur, taille_erreur, "%s", message);
}

int parseur_parser(const Jeton jetons[], size_t nombre_jetons,
                   Expression *expression, char *erreur, size_t taille_erreur)
{
    if (jetons == NULL || expression == NULL)
    {
        definir_erreur(erreur, taille_erreur, "Paramètres invalides pour le parseur.");
        return 0;
    }

    if (nombre_jetons != 3)
    {
        definir_erreur(erreur, taille_erreur,
                       "Une expression doit contenir deux nombres et un opérateur.");
        return 0;
    }

    if (jetons[0].type != JETON_NOMBRE ||
        jetons[1].type != JETON_OPERATEUR ||
        jetons[2].type != JETON_NOMBRE)
    {
        definir_erreur(erreur, taille_erreur,
                       "Syntaxe attendue : nombre opérateur nombre.");
        return 0;
    }

    expression->operande1 = jetons[0].nombre;
    expression->operande2 = jetons[2].nombre;
    expression->operateur = jetons[1].operateur;
    return 1;
}
