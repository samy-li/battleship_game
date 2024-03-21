#ifndef STATISTIQUES_H
#define STATISTIQUES_H


// structure qui permettra de representer le contenu du fichier
typedef struct {
    int coups_total;
    int coups_a_l_eau;
    int coups_deja_joue;
    int coups_touche;
    int nombre_lettres_sans_doublons;
    char dernier_navire_coule[50];
} Statistiques;

void initialiser_statistiques(Statistiques *stats);
void mettre_a_jour_statistiques(Statistiques *stats, int nb_coup,int nb_coup_eau, int nb_coup_deja_joue, int nb_coup_touche, char *nom_dernier_nav_coule, int nb_lettre_s_d);
void ecrire_statistiques_fichier(const char *nom_fichier, Statistiques *stats);
int nombre_lettres_sans_doublons(char chaine[]);
