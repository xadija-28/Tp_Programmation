/*
 * Fichier  : lexer.c
 * Objectif : Découper une expression en nombres et opérateurs.
 * Auteurs  : BA Khadidiatou, MBAYE
 */

#include "lexer.h"

#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>

static void definir_erreur(char *erreur, size_t taille_erreur, const char *message)
{
    if (erreur != NULL && taille_erreur > 0)
        snprintf(erreur, taille_erreur, "%s", message);
}

int lexer_tokeniser(const char *texte, Jeton jetons[], size_t capacite,
                    size_t *nombre_jetons, char *erreur, size_t taille_erreur)
{
    if (texte == NULL || jetons == NULL || nombre_jetons == NULL || capacite == 0)
    {
        definir_erreur(erreur, taille_erreur, "Paramètres invalides pour le tokenizeur.");
        return 0;
    }

    *nombre_jetons = 0;
    const char *position = texte;
    int attend_nombre = 1;

    while (*position != '\0')
    {
        if (isspace((unsigned char)*position))
        {
            position++;
            continue;
        }

        int signe_nombre = attend_nombre &&
            (*position == '+' || *position == '-') &&
            (isdigit((unsigned char)position[1]) ||
             (position[1] == '.' && isdigit((unsigned char)position[2])));
        int debut_nombre = isdigit((unsigned char)*position) ||
            (*position == '.' && isdigit((unsigned char)position[1])) ||
            signe_nombre;

        if (debut_nombre)
        {
            if (*nombre_jetons >= capacite)
            {
                definir_erreur(erreur, taille_erreur, "Expression trop longue.");
                return 0;
            }

            errno = 0;
            char *fin;
            double valeur = strtod(position, &fin);
            if (fin == position || errno == ERANGE)
            {
                definir_erreur(erreur, taille_erreur, "Nombre invalide ou hors limites.");
                return 0;
            }

            jetons[*nombre_jetons].type = JETON_NOMBRE;
            jetons[*nombre_jetons].nombre = valeur;
            jetons[*nombre_jetons].operateur = '\0';
            (*nombre_jetons)++;
            position = fin;
            attend_nombre = 0;
            continue;
        }

        if (*position == '+' || *position == '-' ||
            *position == '*' || *position == '/')
        {
            if (attend_nombre)
            {
                definir_erreur(erreur, taille_erreur,
                               "Opérateur sans nombre à gauche ou opérande manquant.");
                return 0;
            }

            if (*nombre_jetons >= capacite)
            {
                definir_erreur(erreur, taille_erreur, "Expression trop longue.");
                return 0;
            }

            jetons[*nombre_jetons].type = JETON_OPERATEUR;
            jetons[*nombre_jetons].nombre = 0.0;
            jetons[*nombre_jetons].operateur = *position;
            (*nombre_jetons)++;
            position++;
            attend_nombre = 1;
            continue;
        }

        definir_erreur(erreur, taille_erreur,
                       "Caractère non autorisé dans l'expression.");
        return 0;
    }

    if (*nombre_jetons == 0)
    {
        definir_erreur(erreur, taille_erreur, "Expression vide.");
        return 0;
    }

    if (attend_nombre)
    {
        definir_erreur(erreur, taille_erreur, "Il manque un nombre après l'opérateur.");
        return 0;
    }

    return 1;
}
