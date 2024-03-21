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
