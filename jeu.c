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

void proposition_joueur(int ***plateau, int ***prop, int *nb_coule, int *nb_coup, int *nb_touche_nav, int taille_plateau, Navire nav[],int *nb_coup_eau, int *nb_deja_joue,int *nb_coup_touche,char *nom_dernier_nav_coule, int *nb_lettre_s_d, int nbr_navires)  {
   int x, y;
   printf("Entrez les coordonnees (x, y) de la case a jouer : ");
   scanf("%d %d", &x, &y);

    // Verifier si les coordonnees sont valides
      while (x < 0 || x >= taille_plateau || y < 0 || y >= taille_plateau) {
        printf("Coordonnees invalides. Veuillez saisir a nouveau.\n");
        printf("Entrez les coordonnees (x, y) de la case a jouer : ");
        scanf("%d %d", &x, &y);
    }

    // Verifier si la case a deje ete jouee
    if ((*prop)[x][y] == -1) {
        printf("deja joue\n");
        (*nb_deja_joue)++;
        return;
    }

    // Mettre a jour le nombre de coups joues
    (*nb_coup)++;

    // Verifier si la case contient un navire
    if ((*plateau)[x][y] == 1) {
        printf("touche\n");
        (*nb_coup_touche)++;

        (*prop)[x][y] = -1; // Marquer comme touche


        // Verifier quel navire est touche
   for (int i = 0; i < nbr_navires; i++) {
            int x_nav = nav[i].premiere_case.x;
            int y_nav = nav[i].premiere_case.y;
            int sens = nav[i].sens;
            int taille = nav[i].taille;


            // Verifier si la case touchee correspond à une partie du navire
            if ((sens == 0 && x <= x_nav && x < x_nav + taille && y == y_nav) ||
            (sens == 1 && x == x_nav && y >= y_nav && y < y_nav + taille) ||
            (sens == 2 && x >= x_nav - taille + 1 && x >= x_nav && y == y_nav) ||
            (sens == 3 && x == x_nav && y <= y_nav && y > y_nav - taille))  {
                nb_touche_nav[i]++; // Mettre a jour le nombre de coups touches pour ce navire
                if(*nb_coup_touche == 1){
                 *nb_lettre_s_d = nombre_lettres_sans_doublons(nom_navire(nav[i]));
            }

                // Verifier si le navire est coule
                if (nb_touche_nav[i] == taille) {
                    printf("Le %s de taille %d a coule!\n",nom_navire(nav[i]), i, taille);
                    (*nb_coule)++;
                    printf("%s \n", nom_navire(nav[i]));
                    char nom_nav[50];
                    strcpy(nom_dernier_nav_coule, nom_navire(nav[i]));
                    break;
                }
            }
        }
    } else {
        printf("a l'eau.\n");
        (*prop)[x][y] = -1;
        (*nb_coup_eau) ++;
    }
}

void afficher_grille(int **plateau, int **prop, int taille_plateau) {
    for (int i = 0; i < taille_plateau; i++) {
        for (int j = 0; j < taille_plateau; j++) {
            if(prop[i][j] != -1){
            printf(". ");
            }else if(plateau[i][j] == 1 && prop[i][j] == -1){
               printf("X ");
            }else if(plateau[i][j] == 0 && prop[i][j] == -1){
               printf("O ");
            }

    }
    printf("\n");
}
}
