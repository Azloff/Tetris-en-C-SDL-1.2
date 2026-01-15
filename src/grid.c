#include "include/grid.h"

Cell grid[GRID_HEIGHT][GRID_WIDTH];

void grid_init() {
    for(int y = 0; y < GRID_HEIGHT; y++)
        for(int x = 0; x < GRID_WIDTH; x++) {
            grid[y][x].occupied = 0;
            grid[y][x].color[0] = 0;
            grid[y][x].color[1] = 0;
            grid[y][x].color[2] = 0;
        }
}

/* renvoie 1 si la case est bloquée ou hors grille */
int grid_is_occupied(int x, int y) {
    if(x < 0 || x >= GRID_WIDTH || y >= GRID_HEIGHT)
        return 1;
    if(y < 0) 
        return 0;
    return grid[y][x].occupied;
}

/* verrouille une pièce dans la grille */
void grid_lock_piece(int x, int y, int shape[4][4], int color[3]) {
    for(int j = 0; j < 4; j++)
        for(int i = 0; i < 4; i++)
            if(shape[j][i]) {
                grid[y + j][x + i].occupied = 1;
                grid[y + j][x + i].color[0] = color[0];
                grid[y + j][x + i].color[1] = color[1];
                grid[y + j][x + i].color[2] = color[2];
            }
}

/* supprime les lignes pleines et décale vers le bas, renvoie le nombre de lignes supprimées */
int grid_clear_lines() {
    int lines = 0;

    for(int y = 0; y < GRID_HEIGHT; y++) {
        int full = 1;
        for(int x = 0; x < GRID_WIDTH; x++)
            if(!grid[y][x].occupied) full = 0;

        if(full) {
            lines++;
            for(int yy = y; yy > 0; yy--)
                for(int x = 0; x < GRID_WIDTH; x++)
                    grid[yy][x] = grid[yy-1][x];

            for(int x = 0; x < GRID_WIDTH; x++) {
                grid[0][x].occupied = 0;
                grid[0][x].color[0] = 0;
                grid[0][x].color[1] = 0;
                grid[0][x].color[2] = 0;
            }
            y--;
        }
    }

    return lines;
}