/*
 * Fichier  : evaluation.h
 * Objectif : Déclarer l'évaluation d'une opération arithmétique.
 * Auteurs  : BA Khadidiatou, MBAYE
 */

#ifndef EVALUATION_H
#define EVALUATION_H

#include <stddef.h>

#include "parseur.h"

int evaluation_evaluer(const Expression *expression, double *resultat,
                       char *erreur, size_t taille_erreur);

#endif
