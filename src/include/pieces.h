#ifndef PIECES_H
#define PIECES_H

typedef struct {
    int x, y;                 /* position dans la grille */
    int shape[4][4];          /* matrice 4x4 de la forme */
    int color[3];             /* couleur RGB */
} Piece;

Piece piece_generate();
int piece_can_move(Piece *p, int dx, int dy);
void piece_move(Piece *p, int dx, int dy);
void piece_rotate(Piece *p);

#endif