#include "jeu.h"
#include"stats.h"
#include<string.h>
#include<stdbool.h>



int main(int argc, char *argv[]){
   int taille_plateau;

   // Demander au joeur de saisir la taille du plateau
   do {
    printf("Saisissez la taille du plateau (minimum 6 et maximum 100)\n");
        scanf("%d", &taille_plateau);
     } while (taille_plateau < 6 || taille_plateau > 100);


   return 0;
}
