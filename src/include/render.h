#ifndef RENDER_H
#define RENDER_H

#include <SDL.h>
#include "pieces.h"

/* initialisation du rendu */
void render_init();
void render_clear();
void render_grid_background();
void render_grid_blocks();
void render_piece(Piece *p);
/* affiche le score */
void render_score();
void render_border();
void render_present();

/* définir la surface SDL partagée par render.c */
void render_set_screen(SDL_Surface *s);

/* helpers UI en jeu (prot. ajoutées pour éviter les déclarations implicites) */
void render_draw_ingame_menu_button(void);
void render_draw_pause_overlay(void);

/* nouveaux helpers */
void render_draw_game_over(int final_score); /* affiche écran "Game Over" */
void render_draw_menu_background(void);      /* fond décoratif Tetris pour le menu */
void render_draw_menu_highscores(int *scores, int count); /* affiche les high scores */

#endif