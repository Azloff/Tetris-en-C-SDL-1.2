#ifndef SAVE_H
#define SAVE_H

#include <stddef.h>

int save_score(const char *player, int score);
int save_player(const char *player);
int load_player(char *player, size_t len);

#endif