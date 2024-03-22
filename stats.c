#include "stats.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>


void initialiser_statistiques(Statistiques *stats) {
    stats->coups_total = 0;
    stats->coups_a_l_eau = 0;
    stats->coups_deja_joue = 0;
    stats->coups_touche = 0;
    stats->nombre_lettres_sans_doublons = 0;
    stats->dernier_navire_coule[0] = '\0';
}


void mettre_a_jour_statistiques(Statistiques *stats, int nb_coup,int nb_coup_eau, int nb_coup_deja_joue, int nb_coup_touche, char *nom_dernier_nav_coule, int nb_lettre_s_d) {
    stats->coups_total = nb_coup;
    stats->coups_a_l_eau = nb_coup_eau;
    stats->coups_deja_joue = nb_coup_deja_joue;
    stats->coups_touche = nb_coup_touche;
     if (nom_dernier_nav_coule != NULL) {
        strncpy(stats->dernier_navire_coule, nom_dernier_nav_coule, sizeof(stats->dernier_navire_coule) - 1);
        stats->dernier_navire_coule[sizeof(stats->dernier_navire_coule) - 1] = '\0';
    } else {
        stats->dernier_navire_coule[0] = '\0';
    }

    stats->nombre_lettres_sans_doublons = nb_lettre_s_d;


}
void ecrire_statistiques_fichier(const char *nom_fichier, Statistiques *stats) {
    FILE *fichier = fopen(nom_fichier, "w");
    if (fichier != NULL) {
        fprintf(fichier, "Nombre total de coups : %d\n", stats->coups_total);
        fprintf(fichier, "Nombre de coups a l'eau : %d\n", stats->coups_a_l_eau);
        fprintf(fichier, "Nombre de coups deja joues : %d\n", stats->coups_deja_joue);
        fprintf(fichier, "Nombre de coups touches : %d\n", stats->coups_touche);
        fprintf(fichier, "Lettres uniques du nom du premier navire touche : %d\n", stats->nombre_lettres_sans_doublons);
        fprintf(fichier, "Nom du dernier navire coule : %s\n", stats->dernier_navire_coule);
        fclose(fichier);
    } else {
        printf("Erreur : Impossible d'ouvrir le fichier pour ecrire les statistiques.\n");
    }
}

int nombre_lettres_sans_doublons(char chaine[]) {
    int occurences[26] = {0}; // Tableau pour compter les occurrences de chaque lettre (26 lettres de l'alphabet)
    // Parcourir la chaine de caracteres
    for (size_t i = 0; i < strlen(chaine); i++) {
        char c = tolower(chaine[i]);
        // Ignorer les caracteres qui ne sont pas des lettres
        if (c >= 'a' && c <= 'z') {
            occurences[chaine[i] - 'a']++; // Incrementer le compteur pour la lettre correspondante
        }
    }

    int count = 0;
    // Parcourir le tableau d'occurrences pour compter le nombre de lettres sans doublons
    for (int j = 0; j < 26; j++) {
        if (occurences[j] == 1) {
            count++;
        }
    }

    return count;
}
