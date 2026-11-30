/*
 * Fichier  : aire.c
 * Objectif : Illustrer la compilation d'une fonction de calcul de l'aire.
 * Auteurs  : BA Khadidiatou, MBAYE
 */

#include <math.h>  /* M_PI */

#include <stdio.h>

/* Le calcul est séparé de l'affichage pour pouvoir le réutiliser. */
float calculer_aire(float rayon)
{
    return M_PI * rayon * rayon;
}

int main(void)
{
    float rayon = 5.0f;
    float aire = calculer_aire(rayon);

    printf("L'aire du cercle de rayon %.2f est %.2f\n", rayon, aire);
    return 0;
}

