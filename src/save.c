#include "include/save.h"
#include <stdio.h>
#include <time.h>
#include <string.h>

/* ajoute le score dans scores.txt et sessions.txt */
int save_score(const char *player, int score) {
    FILE *f = fopen("scores.txt", "a");
    if(!f) return -1;
    fprintf(f, "%d\n", score);
    fclose(f);

    FILE *s = fopen("sessions.txt", "a");
    if(s) {
        time_t t = time(NULL);
        fprintf(s, "%ld %s %d\n", (long)t, player ? player : "", score);
        fclose(s);
    }
    return 0;
}

/* sauvegarde le nom du joueur */
int save_player(const char *player) {
    if(!player) return -1;
    FILE *f = fopen("player.txt", "w");
    if(!f) return -1;
    fprintf(f, "%s\n", player);
    fclose(f);
    return 0;
}

/* charge le nom du joueur depuis player.txt */
int load_player(char *player, size_t len) {
    if(!player || len == 0) return -1;
    FILE *f = fopen("player.txt", "r");
    if(!f) return -1;
    char buf[256] = {0};
    if(!fgets(buf, sizeof(buf), f)) {
        fclose(f);
        return -1;
    }
    fclose(f);
    /* supprime le saut de ligne */
    size_t r = strcspn(buf, "\r\n");
    buf[r] = '\0';
    strncpy(player, buf, len-1);
    player[len-1] = '\0';
    return 0;
}