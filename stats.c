#include "stats.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>


void initialiser_statistiques(Statistiques *stats) {
    stats->coups_total = 0;
    stats->coups_a_l_eau = 0;
    stats->coups_deja_joue = 0;
    stats->coups_touche = 0;
    stats->nombre_lettres_sans_doublons = 0;
    stats->dernier_navire_coule[0] = '\0';
}
