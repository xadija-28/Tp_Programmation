/*
 * Fichier  : repl.c
 * Objectif : Interpréteur de commandes et évaluateur d'expressions simples.
 *            Commandes : echo, date, help/aide, version, quit/quitter.
 * Auteurs  : BA Khadidiatou, MBAYE
 */

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "postfixe.h"

typedef void (*CommandeFunc)(char *argument);

typedef struct
{
    const char *nom;
    CommandeFunc fonction;
} Commande;

static void afficher_version(char *argument)
{
    (void)argument;
    printf("Version: 1.0.0\n");
}

static void afficher_aide(char *argument)
{
    (void)argument;
    printf("Commandes disponibles :\n");
    printf("  echo <texte>   - Affiche le texte saisi\n");
    printf("  date           - Affiche la date et l'heure\n");
    printf("  help / aide    - Affiche cette aide\n");
    printf("  version        - Affiche la version de l'interpreteur\n");
    printf("  quit / quitter - Ferme l'interpreteur\n");
    printf("  <expression>   - Calcule avec + - * / : 3 + 4 * 5, (3 + 4) * 5\n");
    printf("                   ou en notation postfixée : 3 4 5 * +\n");
}

static void traiter_echo(char *argument)
{
    printf("Echo: %s\n", argument != NULL ? argument : "");
}

static void traiter_quit(char *argument)
{
    (void)argument;
    printf("Arrêt...\n");
    exit(EXIT_SUCCESS);
}

static void traiter_date(char *argument)
{
    (void)argument;

    time_t maintenant = time(NULL);
    struct tm *date = localtime(&maintenant);
    char texte_date[64];

    if (date != NULL && strftime(texte_date, sizeof(texte_date),
                                 "%d/%m/%Y %H:%M:%S", date) > 0)
        printf("Date: %s\n", texte_date);
    else
        printf("Erreur : impossible d'obtenir la date.\n");
}

static const Commande commandes[] =
{
    { "echo", traiter_echo },
    { "date", traiter_date },
    { "help", afficher_aide },
    { "aide", afficher_aide },
    { "version", afficher_version },
    { "quit", traiter_quit },
    { "quitter", traiter_quit }
};

static int nom_commande_egal(const char *saisie, const char *nom)
{
    while (*saisie != '\0' && *nom != '\0')
    {
        if (tolower((unsigned char)*saisie) != tolower((unsigned char)*nom))
            return 0;
        saisie++;
        nom++;
    }

    return *saisie == '\0' && *nom == '\0';
}

static int semble_expression(const char *texte)
{
    while (isspace((unsigned char)*texte))
        texte++;

    return isdigit((unsigned char)*texte) || *texte == '.' || *texte == '(' ||
           *texte == '+' || *texte == '-' || *texte == '*' || *texte == '/';
}

/* Une expression infixée correcte ne finit jamais par un opérateur, alors
   qu'un calcul postfixé finit toujours par un : on regarde donc la fin */
static int semble_postfixe(const char *texte)
{
    char dernier = '\0';

    for (; *texte != '\0'; texte++)
    {
        if (!isspace((unsigned char)*texte))
            dernier = *texte;
    }

    return dernier == '+' || dernier == '-' || dernier == '*' || dernier == '/';
}

static void traiter_expression(const char *texte)
{
    char postfixe[2048];      /* la conversion ajoute des espaces */
    const char *a_evaluer = texte;
    double resultat;
    char erreur[128];
    int valide = 1;

    /* une expression déjà postfixée n'a pas besoin d'être convertie */
    if (!semble_postfixe(texte))
    {
        valide = infixe_vers_postfixe(texte, postfixe, sizeof(postfixe),
                                      erreur, sizeof(erreur));
        a_evaluer = postfixe;
    }

    if (!valide || !evaluer_postfixe(a_evaluer, &resultat, erreur, sizeof(erreur)))
    {
        printf("Erreur de calcul : %s\n", erreur);
        return;
    }

    printf("%.15g\n", resultat);
}

int main(void)
{
    char ligne[1024];
    char commande[sizeof(ligne)];

    while (1)
    {
        printf("> ");
        fflush(stdout);

        if (fgets(ligne, sizeof(ligne), stdin) == NULL)
        {
            printf("\n");
            break;
        }

        size_t longueur = strcspn(ligne, "\n");
        if (ligne[longueur] == '\n')
        {
            ligne[longueur] = '\0';
        }
        else if (!feof(stdin))
        {
            int caractere;
            while ((caractere = getchar()) != '\n' && caractere != EOF)
            {
            }
            printf("Erreur : la ligne saisie est trop longue.\n");
            continue;
        }

        memcpy(commande, ligne, longueur + 1);
        char *nom = commande;
        while (isspace((unsigned char)*nom))
            nom++;

        if (*nom == '\0')
            continue;

        char *argument = nom;
        while (*argument != '\0' && !isspace((unsigned char)*argument))
            argument++;

        if (*argument != '\0')
        {
            *argument++ = '\0';
            while (isspace((unsigned char)*argument))
                argument++;
            if (*argument == '\0')
                argument = NULL;
        }
        else
        {
            argument = NULL;
        }

        int trouve = 0;
        for (size_t i = 0; i < sizeof(commandes) / sizeof(commandes[0]); i++)
        {
            if (nom_commande_egal(nom, commandes[i].nom))
            {
                commandes[i].fonction(argument);
                trouve = 1;
                break;
            }
        }

        if (!trouve && semble_expression(ligne))
        {
            traiter_expression(ligne);
            trouve = 1;
        }

        if (!trouve)
        {
            printf("Commande inconnue. Vérifiez l'orthographe ou la casse, "
                   "puis tapez 'aide' pour voir les commandes.\n");
        }
    }

    return EXIT_SUCCESS;
}
