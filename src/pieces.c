#include "include/pieces.h"
#include "include/grid.h"
#include <string.h>
#include <stdlib.h>
#include <time.h>

/* formes 4x4 */
static int SHAPE_I[4][4] = {
    {0,0,0,0},
    {1,1,1,1},
    {0,0,0,0},
    {0,0,0,0}
};

static int SHAPE_O[4][4] = {
    {1,1,0,0},
    {1,1,0,0},
    {0,0,0,0},
    {0,0,0,0}
};

static int SHAPE_T[4][4] = {
    {0,1,0,0},
    {1,1,1,0},
    {0,0,0,0},
    {0,0,0,0}
};

static int SHAPE_S[4][4] = {
    {0,1,1,0},
    {1,1,0,0},
    {0,0,0,0},
    {0,0,0,0}
};

static int SHAPE_Z[4][4] = {
    {1,1,0,0},
    {0,1,1,0},
    {0,0,0,0},
    {0,0,0,0}
};

static int SHAPE_J[4][4] = {
    {1,0,0,0},
    {1,1,1,0},
    {0,0,0,0},
    {0,0,0,0}
};

static int SHAPE_L[4][4] = {
    {0,0,1,0},
    {1,1,1,0},
    {0,0,0,0},
    {0,0,0,0}
};

typedef struct {
    int (*shape)[4];
    int color[3];
} ShapeWithColor;

/* formes avec couleurs (noms en français simplifiés) */
static ShapeWithColor ALL_SHAPES[7] = {
    {SHAPE_I, {0, 255, 255}},   /* I - cyan */
    {SHAPE_O, {255, 255, 0}},   /* O - jaune */
    {SHAPE_T, {128, 0, 128}},   /* T - violet */
    {SHAPE_S, {0, 255, 0}},     /* S - vert */
    {SHAPE_Z, {255, 0, 0}},     /* Z - rouge */
    {SHAPE_J, {0, 0, 255}},     /* J - bleu */
    {SHAPE_L, {255, 165, 0}}    /* L - orange */
};

Piece piece_generate() {
    static int first = 1;
    static int bag[7] = {0,1,2,3,4,5,6};
    static int index = 7;
    
    if(first) {
        srand(time(NULL));
        first = 0;
    }
    
    if(index >= 7) {
        for(int i = 6; i > 0; i--) {
            int j = rand() % (i + 1);
            int temp = bag[i];
            bag[i] = bag[j];
            bag[j] = temp;
        }
        index = 0;
    }
    
    int shape_index = bag[index++];
    Piece p;
    p.x = 3;
    p.y = 0;
    memcpy(p.shape, ALL_SHAPES[shape_index].shape, sizeof(p.shape));
    memcpy(p.color, ALL_SHAPES[shape_index].color, sizeof(p.color));
    
    return p;
}

/* vérifie si la pièce peut se déplacer */
int piece_can_move(Piece *p, int dx, int dy) {
    for(int j=0;j<4;j++)
        for(int i=0;i<4;i++)
            if(p->shape[j][i])
                if(grid_is_occupied(p->x + i + dx, p->y + j + dy))
                    return 0;
    return 1;
}

/* déplace la pièce si possible */
void piece_move(Piece *p, int dx, int dy) {
    if(piece_can_move(p, dx, dy)) {
        p->x += dx;
        p->y += dy;
    }
}

/* rotation horaire si possible */
void piece_rotate(Piece *p) {
    int tmp[4][4];

    for(int j=0;j<4;j++)
        for(int i=0;i<4;i++)
            tmp[i][3-j] = p->shape[j][i];

    /* vérifie collision après rotation */
    for(int j=0;j<4;j++)
        for(int i=0;i<4;i++)
            if(tmp[j][i])
                if(grid_is_occupied(p->x + i, p->y + j))
                    return;

    memcpy(p->shape, tmp, sizeof(tmp));
}