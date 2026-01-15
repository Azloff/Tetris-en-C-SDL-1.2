#include "include/game.h"
#include "include/grid.h"
#include "include/render.h"
#include <SDL.h>

static Piece current;
static Uint32 lastFall = 0;
static Uint32 lastMove = 0;

/* score global (nombre de lignes) */
int score = 0;
/* indique si la partie est terminée (1 = game over) */
int game_over = 0;

void game_init() {
    grid_init();
    render_init();
    current = piece_generate();
    score = 0;  /* initialise le score */
    game_over = 0;
}

void game_update() {
    if(game_over) return; /* plus d'update si fin de partie */

    Uint32 now = SDL_GetTicks();
    Uint8 *keys = SDL_GetKeyState(NULL);

    if(now - lastMove > 100) {
        lastMove = now;
        
        if(keys[SDLK_LEFT]) {
            piece_move(&current, -1, 0);
        }
        if(keys[SDLK_RIGHT]) {
            piece_move(&current, 1, 0);
        }
    }

    if(keys[SDLK_DOWN]) {
        if(now - lastMove > 50) {
            lastMove = now;
            piece_move(&current, 0, 1);
        }
    }
    
    if(keys[SDLK_UP]) {
        piece_rotate(&current);
        while(keys[SDLK_UP]) {
            SDL_PumpEvents();
            keys = SDL_GetKeyState(NULL);
        }
    }

    if(now - lastFall > 500) {
        lastFall = now;

        if(piece_can_move(&current, 0, 1)) {
            current.y++;
        } else {
            grid_lock_piece(current.x, current.y, current.shape, current.color);
            int lines_cleared = grid_clear_lines();
            score += lines_cleared;  
            
            current = piece_generate();
            
            /* si la nouvelle pièce ne peut pas apparaître => game over (on laisse la grille visible) */
            if(!piece_can_move(&current, 0, 0)) {
                game_over = 1;
            }
        }
    }
}

void game_render() {
    /* ne fait que dessiner sur la surface — ne flip pas ici */
    render_clear();
    render_grid_background(); 
    render_grid_blocks();      
    render_piece(&current);
    render_border();          
    /* render_score et render_present seront appelés par main.c */
}