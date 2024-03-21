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

Navire initialisation_navire(int taille, int taille_plateau) {
    int sens = nb_aleatoire(4);
    Case premiere_case = {nb_aleatoire(taille_plateau), nb_aleatoire(taille_plateau)};
    Navire navire = {sens, premiere_case, taille};
    return navire;
}

void placer_navire(int **plateau, int taille_plateau, Navire *nav) {
    int x = nav->premiere_case.x;
    int y = nav->premiere_case.y;

    if (nav->sens == 0) { // direction vers le haut
        for (int j = 0; j < nav->taille; j++) {
            plateau[x - j][y] = 1;
        }
    } else if (nav->sens == 1) { // direct a droite
        for (int j = 0; j < nav->taille; j++) {
            plateau[x][y + j] = 1;
        }
    } else if (nav->sens == 2) { // direction en bas
        for (int j = 0; j < nav->taille; j++) {
            plateau[x + j][y] = 1;
        }
    } else if (nav->sens == 3) { // direction a gauche
        for (int j = 0; j < nav->taille; j++) {
            plateau[x][y - j] = 1;
        }
    }
}

char* nom_navire(Navire nav){
   if(nav.taille == 2){
      return "Torpilleur\0";
   }else if(nav.taille == 3){
      return "Contre-torpilleur\0";
   }else if(nav.taille == 4){
      return "Croisuer\0";
   }else if(nav.taille == 5){
      return "Porte-avion\0";
   }
   return 0;
}
