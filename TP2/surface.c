/*
 * Fichier  : surface.c
 * Objectif : Calculer la surface d'une sphère à partir de son rayon.
 * Auteurs  : BA Khadidiatou, MBAYE
 */

#include <math.h>

#include "sphere.h"

float calculer_surface(float rayon)
{
    return 4 * M_PI * pow(rayon, 2);
}
