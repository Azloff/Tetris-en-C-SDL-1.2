#define SDL_MAIN_HANDLED
#include <SDL.h>
#include <stdio.h>
#include "include/game.h"
#include "include/menu.h"
#include "include/save.h"
#include "include/render.h"

/* point d'entrée du programme */
int main(int argc, char *argv[]) {
    (void)argc; (void)argv;
    SDL_Init(SDL_INIT_VIDEO);

    /* crée la fenêtre et l'enregistre pour le rendu */
    SDL_Surface *screen = SDL_SetVideoMode(400, 600, 32, SDL_SWSURFACE);
    if(!screen) {
        fprintf(stderr, "ERROR: cannot create window: %s\n", SDL_GetError());
        return 1;
    }
    render_set_screen(screen);

    char player[32] = "";
    if(menu_show(player, sizeof(player)) == 0) {
        printf("Joueur: %s\n", player);
    } else {
        SDL_Quit();
        return 0;
    }

    game_init();

    int running = 1;
    int paused = 0;         /* indique si le jeu est en pause */
    int overlay_shown = 0;  /* overlay pause visible */
    SDL_Event e;

    while(running) {
        while(SDL_PollEvent(&e)) {
            if(e.type == SDL_QUIT) {
                running = 0;
            }
            if(e.type == SDL_MOUSEBUTTONDOWN) {
                int mx = e.button.x, my = e.button.y;

                if(game_over) {
                    /* si game over, gérer boutons Retry / Main Menu.
                       boutons dessinés par render_draw_game_over : position dépend de panel centré.
                       On reproduit les same hitboxes : calcul à partir de screen size. */
                    int pw = 320, ph = 220;
                    int px = (screen->w - pw)/2, py = (screen->h - ph)/2;
                    int bx = px + 12 + (pw - 24 - 160)/2;
                    int retry_y = py + 12 + 96;
                    int mm_y = py + 12 + 156;
                    /* Retry */
                    if(mx >= bx && mx <= bx + 160 && my >= retry_y && my <= retry_y + 46) {
                        game_init(); /* relancer la partie */
                        continue;
                    }
                    /* Main Menu */
                    if(mx >= bx && mx <= bx + 160 && my >= mm_y && my <= mm_y + 46) {
                        int mret = menu_show(player, sizeof(player));
                        if(mret == 0) {
                            game_init();
                            continue;
                        } else {
                            running = 0;
                            break;
                        }
                    }
                    continue;
                }

                /* clic sur le petit bouton MENU en jeu */
                if(!paused && mx >= 310 && mx <= 390 && my >= 60 && my <= 90) {
                    paused = 1;
                    overlay_shown = 1;
                } else if(paused && overlay_shown) {
                    /* bouton Resume (120,200) w=160 h=46 */
                    if(mx >= 120 && mx <= 280 && my >= 200 && my <= 246) {
                        paused = 0;
                        overlay_shown = 0;
                    }
                    /* bouton Main Menu (120,260) w=160 h=46 */
                    if(mx >= 120 && mx <= 280 && my >= 260 && my <= 306) {
                        int mret = menu_show(player, sizeof(player));
                        if(mret == 0) {
                            game_init();
                            paused = 0;
                            overlay_shown = 0;
                        } else {
                            running = 0;
                            break;
                        }
                    }
                }
            }
            if(e.type == SDL_KEYDOWN) {
                if(e.key.keysym.sym == SDLK_ESCAPE) {
                    if(!game_over) {
                        paused = !paused;
                        overlay_shown = paused;
                    }
                }
            }
        }

        if(!paused && !game_over) {
            game_update();
        }

        /* dessine la frame */
        game_render();

        /* draw score top-right */
        render_score();

        /* draw ingame Menu button always on top */
        render_draw_ingame_menu_button();

        if(paused && overlay_shown) {
            render_draw_pause_overlay();
        }

        if(game_over) {
            render_draw_game_over(score);
        }

        render_present();

        SDL_Delay(16);
    }

    save_score(player, score);

    SDL_Quit();
    return 0;
}