/*
 * Fichier  : evaluation.c
 * Objectif : Calculer une opération arithmétique et signaler ses erreurs.
 * Auteurs  : BA Khadidiatou, MBAYE
 */

#include "evaluation.h"

#include <math.h>
#include <stdio.h>

static void definir_erreur(char *erreur, size_t taille_erreur, const char *message)
{
    if (erreur != NULL && taille_erreur > 0)
        snprintf(erreur, taille_erreur, "%s", message);
}

int evaluation_evaluer(const Expression *expression, double *resultat,
                       char *erreur, size_t taille_erreur)
{
    if (expression == NULL || resultat == NULL)
    {
        definir_erreur(erreur, taille_erreur, "Paramètres invalides pour l'évaluation.");
        return 0;
    }

    switch (expression->operateur)
    {
    case '+':
        *resultat = expression->operande1 + expression->operande2;
        break;
    case '-':
        *resultat = expression->operande1 - expression->operande2;
        break;
    case '*':
        *resultat = expression->operande1 * expression->operande2;
        break;
    case '/':
        if (expression->operande2 == 0.0)
        {
            definir_erreur(erreur, taille_erreur, "Division par zéro impossible.");
            return 0;
        }
        *resultat = expression->operande1 / expression->operande2;
        break;
    default:
        definir_erreur(erreur, taille_erreur, "Opérateur non pris en charge.");
        return 0;
    }

    if (!isfinite(*resultat))
    {
        definir_erreur(erreur, taille_erreur, "Le résultat dépasse les limites numériques.");
        return 0;
    }

    return 1;
}
