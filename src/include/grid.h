#ifndef GRID_H
#define GRID_H

#define GRID_WIDTH 10
#define GRID_HEIGHT 20

typedef struct {
    int occupied;    /* 1 si occupée */
    int color[3];    /* couleur RGB */
} Cell;

extern Cell grid[GRID_HEIGHT][GRID_WIDTH];

void grid_init();
int grid_is_occupied(int x, int y);
void grid_lock_piece(int x, int y, int shape[4][4], int color[3]);
int grid_clear_lines();

#endif