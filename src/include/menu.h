#ifndef MENU_H
#define MENU_H

#include <stddef.h>

/* affiche le menu principal, retourne 0 si on lance la partie, -1 pour quitter */
int menu_show(char *player, size_t len);

#endif