#include"jeu.h"
#include<stdio.h>
#include<stdlib.h>
#include"stats.h"
#include<string.h>
#include<time.h>


void init_nb_aleatoire() {
   srand(time(NULL));
}

int nb_aleatoire(int max) {
   return (rand() % max);
}

void initialisation_plateau(int ***plateau, int taille_plateau) {
    *plateau = (int **)calloc(taille_plateau, sizeof(int *));
    if (*plateau == NULL) {
        perror("L'allocation de la memoire a echoue");
        exit(-1);
    }

    for (int i = 0; i < taille_plateau; ++i) {
        (*plateau)[i] = (int *)calloc(taille_plateau, sizeof(int));
        if ((*plateau)[i] == NULL) {
            perror("L'allocation de  la memoire a echoue");
            exit(-1);
        }
    }
}

void liberer_plateau(int **plateau, int taille_plateau) {
    for (int i = 0; i < taille_plateau; i++) {
        free(plateau[i]);
    }
    free(plateau);
}

