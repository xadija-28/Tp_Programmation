/*
 * Fichier  : cercle.c
 * Objectif : Calculer et afficher l'aire et le périmètre d'un cercle.
 * Auteurs  : BA Khadidiatou, MBAYE
 */

#include <stdio.h>

#define PI 3.14159

int main(void)
{
    double rayon;

    printf("Entrez le rayon du cercle : ");
    if (scanf("%lf", &rayon) != 1)
    {
        fprintf(stderr, "Erreur : veuillez saisir un nombre.\n");
        return 1;
    }

    if (rayon < 0.0)
    {
        fprintf(stderr, "Erreur : le rayon ne peut pas être négatif.\n");
        return 1;
    }

    double aire = PI * rayon * rayon;
    double perimetre = 2.0 * PI * rayon;

    printf("Aire du cercle : %.2f\n", aire);
    printf("Périmètre du cercle : %.2f\n", perimetre);

    return 0;
}