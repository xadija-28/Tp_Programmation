/*
 * Fichier  : lexer.h
 * Objectif : Définir les jetons et l'interface du tokenizeur d'expressions.
 * Auteurs  : BA Khadidiatou, MBAYE
 */

#ifndef LEXER_H
#define LEXER_H

#include <stddef.h>

typedef enum
{
    JETON_NOMBRE,
    JETON_OPERATEUR
} TypeJeton;

typedef struct
{
    TypeJeton type;
    double nombre;
    char operateur;
} Jeton;

#define CAPACITE_JETONS 512

int lexer_tokeniser(const char *texte, Jeton jetons[], size_t capacite,
                    size_t *nombre_jetons, char *erreur, size_t taille_erreur);

#endif
