#include "include/menu.h"
#define SDL_MAIN_HANDLED
#include <SDL.h>
#include <SDL_ttf.h>
#include "include/save.h"
#include "include/render.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static const char *FALLBACK_FONT1 = "C:/Windows/Fonts/arial.ttf";
static const char *FALLBACK_FONT2 = "C:/Windows/Fonts/DejaVuSans.ttf";

/* affiche le menu principal */
int menu_show(char *player, size_t len) {
    SDL_Surface *screen = SDL_GetVideoSurface();
    if(!screen) {
        screen = SDL_SetVideoMode(400, 600, 32, SDL_SWSURFACE);
        if(!screen) return -1;
    }
    render_set_screen(screen);

    if(TTF_Init() != 0) {
        fprintf(stderr, "TTF_Init failed: %s\n", TTF_GetError());
    }

    const char *fontpath = NULL;
    if(SDL_RWFromFile(FALLBACK_FONT1, "rb")) fontpath = FALLBACK_FONT1;
    else if(SDL_RWFromFile(FALLBACK_FONT2, "rb")) fontpath = FALLBACK_FONT2;
    else fontpath = NULL;

    TTF_Font *font = NULL;
    if(fontpath) font = TTF_OpenFont(fontpath, 20);

    SDL_EnableUNICODE(1);
    SDL_EnableKeyRepeat(300, 50);

    int running = 1;
    int show_scores = 1;
    char name[32] = "";
    size_t name_len = 0;
    int ret = -1;

    Uint32 last_typed[32] = {0};

    if(load_player(name, sizeof(name)) == 0) {
        name_len = strlen(name);
        if(name_len > sizeof(name)-1) name_len = sizeof(name)-1;
        if(player && len > 0) {
            strncpy(player, name, len-1);
            player[len-1] = '\0';
        }
        Uint32 now = SDL_GetTicks();
        for(size_t i=0;i<name_len;i++) last_typed[i] = now - 1000;
    }

    int scores[3] = {0,0,0};
    FILE *f = fopen("scores.txt", "r");
    if(f) {
        char line[128];
        int tmp[1024]; int tcount = 0;
        while(fgets(line, sizeof(line), f) && tcount < 1024) {
            tmp[tcount++] = atoi(line);
        }
        fclose(f);
        for(int i = 0; i < 3; i++) {
            int from = tcount - 3 + i;
            if(from >= 0) scores[i] = tmp[from];
            else scores[i] = 0;
        }
    }

    SDL_Event e;
    SDL_Color white = {255,255,255,255};
    SDL_Color black = {0,0,0,255};

    SDL_Surface *surf_title = NULL;
    SDL_Surface *surf_play = NULL;
    SDL_Surface *surf_scores = NULL;
    SDL_Surface *surf_quit = NULL;
    if(font) {
        surf_title = TTF_RenderText_Solid(font, "TETRIS", white);
        surf_play = TTF_RenderText_Solid(font, "PLAY", black);
        surf_scores = TTF_RenderText_Solid(font, "SCORES", black);
        surf_quit = TTF_RenderText_Solid(font, "QUIT", black);
    }

    while(running) {
        while(SDL_PollEvent(&e)) {
            if(e.type == SDL_QUIT) {
                ret = -1;
                running = 0;
                break;
            }
            if(e.type == SDL_MOUSEBUTTONDOWN) {
                int mx = e.button.x, my = e.button.y;
                /* bouton Jouer */
                if(mx >= 140 && mx <= 260 && my >= 260 && my <= 306) {
                    if(name_len > 0) {
                        save_player(name);
                        if(player && len > 0) {
                            strncpy(player, name, len-1);
                            player[len-1] = '\0';
                        }
                        ret = 0;
                        running = 0;
                        break;
                    }
                }
                /* bouton Scores */
                if(mx >= 140 && mx <= 260 && my >= 320 && my <= 366) {
                    show_scores = !show_scores;
                }
                /* bouton Quitter */
                if(mx >= 140 && mx <= 260 && my >= 380 && my <= 426) {
                    ret = -1;
                    running = 0;
                    break;
                }
            }
            if(e.type == SDL_KEYDOWN) {
                /* Echap quitte le menu */
                if(e.key.keysym.sym == SDLK_ESCAPE) {
                    ret = -1;
                    running = 0;
                    break;
                }
                if(e.key.keysym.sym == SDLK_BACKSPACE) {
                    if(name_len > 0) { name[--name_len] = '\0'; last_typed[name_len]=0; }
                } else if(e.key.keysym.sym == SDLK_RETURN || e.key.keysym.sym == SDLK_KP_ENTER) {
                    if(name_len > 0) {
                        save_player(name);
                        if(player && len > 0) {
                            strncpy(player, name, len-1);
                            player[len-1] = '\0';
                        }
                        ret = 0;
                        running = 0;
                        break;
                    }
                } else {
                    char c = 0;
                    Uint16 uni = e.key.keysym.unicode;
                    if(uni >= 32 && uni < 128) c = (char)uni;
                    else if(e.key.keysym.sym >= 32 && e.key.keysym.sym < 128)
                        c = (char)e.key.keysym.sym;
                    if(c && name_len + 1 < sizeof(name)) {
                        name[name_len] = c;
                        name_len++;
                        name[name_len] = '\0';
                        last_typed[name_len-1] = SDL_GetTicks();
                    }
                }
            }
        }

        /* fond menu décoratif */
        SDL_FillRect(screen, NULL, SDL_MapRGB(screen->format, 10,10,10));
        render_draw_menu_background();

        SDL_Rect title_r = {80, 30, 240, 40};
        SDL_FillRect(screen, &title_r, SDL_MapRGB(screen->format, 40,40,40));
        if(surf_title) {
            SDL_Rect dst = {140, 34, 0,0};
            SDL_BlitSurface(surf_title, NULL, screen, &dst);
        }

        SDL_Rect input = {80, 150, 240, 40};
        SDL_FillRect(screen, &input, SDL_MapRGB(screen->format, 200,200,200));

        Uint32 now = SDL_GetTicks();
        int cx = 90;
        if(font) {
            for(size_t i=0;i<name_len;i++) {
                char chs[2] = {name[i],0};
                Uint32 t0 = last_typed[i];
                if(t0 != 0 && now - t0 < 400) {
                    float a = 1.0f - (now - t0) / 400.0f;
                    if(a < 0) a = 0;
                    SDL_Rect hl = {cx-4, 152, 16, 36};
                    int glow = (int)(180 + 75*a);
                    SDL_FillRect(screen, &hl, SDL_MapRGB(screen->format, glow, 200, 80));
                }
                SDL_Surface *schar = TTF_RenderText_Solid(font, chs, black);
                if(schar) {
                    SDL_Rect dst = {cx, 155, 0,0};
                    SDL_BlitSurface(schar, NULL, screen, &dst);
                    cx += schar->w + 2;
                    SDL_FreeSurface(schar);
                } else {
                    cx += 12;
                }
            }
            if(name_len == 0) {
                SDL_Surface *ph = TTF_RenderText_Solid(font, "Enter name...", black);
                if(ph) { SDL_Rect dst = {90,155,0,0}; SDL_BlitSurface(ph,NULL,screen,&dst); SDL_FreeSurface(ph); }
            }
        } else {
            for(size_t i=0;i<name_len && i<20;i++) {
                SDL_Rect ch = {90 + (int)i*11, 160, 8, 20};
                SDL_FillRect(screen, &ch, SDL_MapRGB(screen->format, 0,0,0));
            }
            if(name_len < 20) {
                if(((now/500) & 1) == 0) {
                    SDL_Rect cursor = {90 + (int)name_len*11, 160, 4, 20};
                    SDL_FillRect(screen, &cursor, SDL_MapRGB(screen->format, 255,255,255));
                }
            }
        }

        /* boutons */
        SDL_Rect play = {140, 260, 120, 46};
        SDL_FillRect(screen, &play, SDL_MapRGB(screen->format, 80,160,80));
        if(surf_play) {
            SDL_Rect dst = {170, 272, 0,0};
            SDL_BlitSurface(surf_play, NULL, screen, &dst);
        }

        SDL_Rect scores_btn = {140, 320, 120, 46};
        SDL_FillRect(screen, &scores_btn, SDL_MapRGB(screen->format, 80,80,160));
        if(surf_scores) {
            SDL_Rect dst = {158, 332, 0,0};
            SDL_BlitSurface(surf_scores, NULL, screen, &dst);
        }

        SDL_Rect quit_btn = {140, 380, 120, 46};
        SDL_FillRect(screen, &quit_btn, SDL_MapRGB(screen->format, 160,80,80));
        if(surf_quit) {
            SDL_Rect dstq = {170, 392, 0,0};
            SDL_BlitSurface(surf_quit, NULL, screen, &dstq);
        }

        /* affiche les high scores de façon propre */
        if(show_scores) {
            render_draw_menu_highscores(scores, 3);
        }

        /* mise à jour titre fenêtre */
        char cap2[128];
        snprintf(cap2, sizeof(cap2), "TETRIS - Name: %s", name[0] ? name : "");
        SDL_WM_SetCaption(cap2, NULL);

        SDL_Flip(screen);
        SDL_Delay(16);
    }

    if(surf_title) SDL_FreeSurface(surf_title);
    if(surf_play) SDL_FreeSurface(surf_play);
    if(surf_scores) SDL_FreeSurface(surf_scores);
    if(surf_quit) SDL_FreeSurface(surf_quit);
    if(font) TTF_CloseFont(font);
    TTF_Quit();
    SDL_EnableUNICODE(0);
    return ret;
}