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


/**
 * Initialise le plateau de jeu avec des valeurs par défaut.
 *
 * @param plateau       Pointeur vers le plateau de jeu.
 * @param taille_plateau    La taille du plateau de jeu.
 */
void initialisation_plateau(int ***plateau, int taille_plateau);


/**
 * Libere la memoire allouee pour le plateau de jeu.
 *
 * @param plateau       Le plateau de jeu a libérer.
 * @param taille_plateau    La taille du plateau de jeu.
 */
void liberer_plateau(int **plateau, int taille_plateau);


/**
 * Verifie si le placement du navire est valide sur le plateau de jeu.
 * 
 * @param plateau       Le plateau de jeu.
 * @param taille_plateau    La taille du plateau de jeu.
 * @param nav           Pointeur vers le navire a placer.
 * @return              Retourne 1 si le placement est valide, sinon 0.
 */
int est_valide(int **plateau, int taille_plateau, Navire *nav);


/**
 * Genere un nombre aleatoire entre 0 et max.
 *
 * @param max   La valeur maximale pour le nombre aleatoire.
 * @return      Le nombre aleatoire genere.
 */
int nb_aleatoire(int max);



/**
 * Initialise le generateur de nombres aleatoires.
 */
void init_nb_aleatoire();



/**
 * Initialise un navire avec une taille donnee et une position aleatoire.
 *
 * @param taille            La taille du navire.
 * @param taille_plateau    La taille du plateau de jeu.
 * @return                  Le navire initialise.
 */
Navire initialisation_navire(int taille, int taille_plateau);


/**
 * Place un navire sur le plateau de jeu.
 * 
 * @param plateau           Le plateau de jeu.
 * @param taille_plateau    La taille du plateau de jeu.
 * @param nav               Le navire a placer.
 */
void placer_navire(int **plateau, int taille_plateau, Navire *nav);


/**
 * Recupere le nom du navire.
 *
 * Cette fonction prend en parametre un navire et retourne son nom sous forme de chaine de caracteres.
 * Le nom du navire est determine en fonction de sa taille.
 *
 * @param nav Le navire dont on veut recuperer le nom.
 * @return Le nom du navire.
 */
char* nom_navire(Navire nav);



/**
 * Demande au joueur de proposer une case a jouer et met a jour les compteurs en consequence.
 *
 * @param plateau Le plateau de jeu.
 * @param prop Le tableau des propositions du joueur.
 * @param nb_coule Le nombre de navires coules.
 * @param nb_coup Le nombre total de coups joues.
 * @param nb_touche_nav Le nombre de coups touches pour chaque navire.
 * @param taille_plateau La taille du plateau de jeu.
 * @param nav Les navires du jeu.
 * @param nb_coup_eau Le nombre total de coups a l'eau.
 * @param nb_deja_joue Le nombre total de coups deja joues.
 * @param nb_touche Le nombre total de coups touches.
 * @param nom_dernier_nav_coule Le nom du dernier navire coule.
 * @param nb_lettre_s_d Le nombre de lettres sans doublons du nom du premier navire touche.
 * @param nbr_navires Le nombre total de navires.
 */
void proposition_joueur(int ***plateau, int ***prop, int *nb_coule, int *nb_coup, int *nb_touche_nav, int taille_plateau, Navire nav[],int *nb_coup_eau, int *nb_deja_joue,int *nb_touche,char *nom_dernier_nav_coule,int *nb_lettre_s_d, int nbr_navires);


/**
 * Affiche l'etat actuel du plateau de jeu.
 * 
 * @param plateau           Le plateau de jeu.
 * @param taille_plateau    La taille du plateau de jeu.
 */
void afficher_plateau(int **plateau, int taille_plateau);



/**
 * Affiche l'avancement du jeu.
 * 
 * @param plateau           Le plateau de jeu.
 * @param prop              Le plateau de propositions du joueur.
 * @param taille_plateau    La taille du plateau de jeu.
 */
void afficher_grille(int **plateau, int **prop, int taille_plateau);


/**
 * Verifie le nombre de navires touches.
 *
 * Cette fonction prend en parametre un tableau contenant le nombre de cases touchees pour chaque navire.
 * Elle parcourt ce tableau et verifie si un navire a ete completement touche, c'est-a-dire si toutes ses cases ont ete touchees.
 * Si un navire est completement touche, il incremente le compteur correspondant.
 *
 * @param nbr_touche_nav Un tableau contenant le nombre de cases touchees pour chaque navire.
 */
void verfier_nbr_nav(int *nbr_touche_nav);




