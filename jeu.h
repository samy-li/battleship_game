#include <stdio.h>
#include <stdlib.h>


#define NBR_NAVIRES 5

typedef struct une_case {
   int x; /* position de la case en x */
   int y; /* position de la case en y */
} Case;

typedef struct navire {
   int sens; /* 0 haut, 1 droite, 2 bas, 3 gauche */
   Case premiere_case;
   int taille;
} Navire;


void initialisation_plateau(int ***plateau, int taille_plateau);

void liberer_plateau(int **plateau, int taille_plateau);

int est_valide(int **plateau, int taille_plateau, Navire *nav);

int nb_aleatoire(int max);

void init_nb_aleatoire();

Navire initialisation_navire(int taille, int taille_plateau);

void placer_navire(int **plateau, int taille_plateau, Navire *nav);


char* nom_navire(Navire nav);

void proposition_joueur(int ***plateau, int ***prop, int *nb_coule, int *nb_coup, int *nb_touche_nav, int taille_plateau, Navire nav[],int *nb_coup_eau, int *nb_deja_joue,int *nb_touche,char *nom_dernier_nav_coule,int *nb_lettre_s_d, int nbr_navires);

void afficher_plateau(int **plateau, int taille_plateau);

void afficher_grille(int **plateau, int **prop, int taille_plateau);

void verfier_nbr_nav(int *nbr_touche_nav);




