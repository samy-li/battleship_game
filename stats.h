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


/**
 * Initialise la structure de statistiques avec des valeurs par défaut.
 * @param stats Un pointeur vers une structure Statistiques à initialiser.
 */
void initialiser_statistiques(Statistiques *stats);


/**
 * Met à jour les statistiques avec les valeurs spécifiées.
 * @param stats Un pointeur vers une structure Statistiques à mettre à jour.
 * @param nb_coup Le nombre total de coups joués.
 * @param nb_coup_eau Le nombre de coups qui ont raté leur cible.
 * @param nb_coup_deja_joue Le nombre de coups déjà joués.
 * @param nb_coup_touche Le nombre de coups qui ont touché une cible.
 * @param nom_dernier_nav_coule Le nom du dernier navire coulé.
 * @param nb_lettre_s_d Le nombre de lettres sans doublons.
 */
void mettre_a_jour_statistiques(Statistiques *stats, int nb_coup,int nb_coup_eau, int nb_coup_deja_joue, int nb_coup_touche, char *nom_dernier_nav_coule, int nb_lettre_s_d);

/**
 * Écrit les statistiques dans un fichier spécifié.
 * @param nom_fichier Le nom du fichier où écrire les statistiques.
 * @param stats Un pointeur vers une structure Statistiques à écrire dans le fichier.
 */
void ecrire_statistiques_fichier(const char *nom_fichier, Statistiques *stats);


/**
 * Compte le nombre de lettres uniques dans une chaîne de caractères.
 * @param chaine La chaîne de caractères dans laquelle compter les lettres uniques.
 * @return Le nombre de lettres sans doublons.
 */
int nombre_lettres_sans_doublons(char chaine[]);
