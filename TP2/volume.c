/*
 * Fichier  : volume.c
 * Objectif : Calculer le volume d'une sphère à partir de son rayon.
 * Auteurs  : BA Khadidiatou, MBAYE
 */

#include <math.h>

#include "sphere.h"

float calculer_volume(float rayon)
{
    /* Les constantes décimales évitent une division entière (4 / 3 vaudrait 1). */
    return (4.0 / 3.0) * M_PI * pow(rayon, 3);
}
