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
