/*
 * Fichier  : postfixe.h
 * Objectif : Déclarer la conversion infixée vers postfixée et l'évaluation.
 * Auteurs  : BA Khadidiatou, MBAYE
 */

#ifndef POSTFIXE_H
#define POSTFIXE_H

#include <stddef.h>

/* Renvoie 1 si la conversion réussit, 0 en cas d'erreur */
int infixe_vers_postfixe(const char *infixe, char *sortie, size_t taille,
                         char *erreur, size_t taille_erreur);

/* Calcule une expression postfixée ; renvoie 1 si réussi, 0 en cas d'erreur */
int evaluer_postfixe(const char *postfixe, double *resultat,
                     char *erreur, size_t taille_erreur);

#endif
