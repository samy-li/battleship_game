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

int est_valide(int **plateau, int taille_plateau, Navire *nav) {
   int x = nav->premiere_case.x;
   int y = nav->premiere_case.y;

   for (int i = 0; i < nav->taille; i++) {
      if (x < 0 || x >= taille_plateau || y < 0 || y >= taille_plateau) {
           return 0;
       }

       if (plateau[x][y] == 1) {
           return 0;
       }
       switch (nav->sens) {
          case 0: // Sens vers le haut
             x--; break;
          case 1: // Sens vers la droite
             y++; break;
          case 2: // Sens vers le bas
             x++; break;
          case 3: // Sens vers la gauche
             y--; break;
       }
   }

    return 1; // Le placement est valide
}
