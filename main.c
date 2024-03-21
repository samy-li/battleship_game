#include "jeu.h"
#include"stats.h"
#include<string.h>
#include<stdbool.h>



int main(int argc, char *argv[]){

   int taille_plateau = 0;
   int **plateau;
   int **prop;
   int nb_coule = 0;
   int nb_coup = 0;
   int nb_coup_eau = 0;
   int nb_deja_joue = 0;
   int nb_nav_touche = 0;
   int nb_coup_touche = 0;
   char dernier_nav[50];
   int nb_lettre_sans_d = 0;
   // permet de definir si le joueur veut des statistques
   bool stat_mode = false;
   Statistiques stats;
   Navire nav[NBR_NAVIRES];
   int nb_touche_nav[NBR_NAVIRES] = {0};

   if (argc == 3 && strcmp(argv[1], "-S")== 0){
      printf("Le mode statistique est active un fichier nome %s sera genere\n", argv[2]);
      stat_mode = true;
      initialiser_statistiques(&stats);
   }else if(argc >= 2) {
      printf("Usage : <%s> -S <nom_du_fichier>",argv[0]);
      exit(-1);
   }

   init_nb_aleatoire();
   // Demander au joeur de saisir la taille du plateau(min 6 et max 100)
   do {
    printf("Saisissez la taille du plateau (minimum 6 et maximum 100)\n");
        scanf("%d", &taille_plateau);
     } while (taille_plateau < 6 || taille_plateau > 100);

   // Initialision du plateau de jeu et la matrice prop
   initialisation_plateau(&plateau, taille_plateau);
   initialisation_plateau(&prop, taille_plateau);

   // Generation des navires
   nav[0] = initialisation_navire(2, taille_plateau);
   nav[1] = initialisation_navire(3, taille_plateau);
   nav[2] = initialisation_navire(3, taille_plateau);
   nav[3] = initialisation_navire(4, taille_plateau);
   nav[4] = initialisation_navire(5, taille_plateau);


   // Validation des navires et mise a jour du plateau
   for (int i = 0; i < NBR_NAVIRES; i++) {
      while (est_valide(plateau, taille_plateau, &nav[i]) != 1) {
         int taille_nav = nav[i].taille;
         nav[i] = initialisation_navire(taille_nav, taille_plateau); // Regenerer le navire si invalide
       }
        // Mise a jour du plateau de jeu avec le navire valide
       placer_navire(plateau, taille_plateau, &nav[i]);
    }

    // Affichage du plateau
   printf("Debut du jeu :\n");
   afficher_grille(plateau, prop, taille_plateau); 
   
      // Jouer tant qu'il reste des navires non coules
   while (nb_coule < NBR_NAVIRES) {
      proposition_joueur(&plateau, &prop, &nb_coule, &nb_coup, nb_touche_nav, taille_plateau, nav, &nb_coup_eau, &nb_deja_joue, &nb_coup_touche,dernier_nav, &nb_lettre_sans_d, NBR_NAVIRES);
      //system("cls");
      printf("Plateau apres votre proposition :\n");
      afficher_grille(plateau, prop, taille_plateau);
         printf("nombre de navires coules %d\n", nb_coule);
      if(stat_mode){
        mettre_a_jour_statistiques(&stats,nb_coup, nb_coup_eau, nb_deja_joue,nb_coup_touche, dernier_nav, nb_lettre_sans_d);
      }
   }


   printf("Bravo !! Vous avez gagne en %d coups.\n", nb_coup);

   // Liberation de la memoire allouee dynamiquement
   liberer_plateau(plateau, taille_plateau);
   liberer_plateau(prop, taille_plateau);

   if(stat_mode){
      ecrire_statistiques_fichier(argv[2],&stats);
      printf("Le fichier %s a ete genere avec succes!\n", argv[20]);
   }

   return 0;

}
