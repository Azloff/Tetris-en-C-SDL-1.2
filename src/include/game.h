#ifndef GAME_H
#define GAME_H

#include "pieces.h"
extern int score; /* score global */
extern int game_over; /* 1 = fin de partie */

void game_init();
void game_update();
void game_render();

#endif
