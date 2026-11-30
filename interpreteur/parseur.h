/*
 * Fichier  : parseur.h
 * Objectif : Définir la représentation d'une opération binaire.
 * Auteurs  : BA Khadidiatou, MBAYE
 */

#ifndef PARSEUR_H
#define PARSEUR_H

#include <stddef.h>

#include "lexer.h"

typedef struct
{
    double operande1;
    double operande2;
    char operateur;
} Expression;

int parseur_parser(const Jeton jetons[], size_t nombre_jetons,
                   Expression *expression, char *erreur, size_t taille_erreur);

#endif
