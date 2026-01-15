#include "include/render.h"
#include "include/grid.h"
#include "include/game.h"
#include <SDL.h>
#include <SDL_ttf.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>

static SDL_Surface *screen = NULL;
static TTF_Font *render_font = NULL;
static const char *FALLBACK_FONT1 = "C:/Windows/Fonts/arial.ttf";
static const char *FALLBACK_FONT2 = "C:/Windows/Fonts/DejaVuSans.ttf";

/* petit logger pour débug */
static void debug_log(const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    fprintf(stderr, "DEBUG rendu: ");
    vfprintf(stderr, fmt, ap);
    fprintf(stderr, "\n");
    va_end(ap);
}

/* initialise la police si nécessaire */
static void ensure_font(void) {
    if(render_font) return;
    if(TTF_WasInit() == 0) {
        if(TTF_Init() != 0) {
            debug_log("TTF_Init failed: %s", TTF_GetError());
            return;
        }
    }
    const char *path = NULL;
    if(SDL_RWFromFile(FALLBACK_FONT1, "rb")) path = FALLBACK_FONT1;
    else if(SDL_RWFromFile(FALLBACK_FONT2, "rb")) path = FALLBACK_FONT2;
    if(path) {
        render_font = TTF_OpenFont(path, 18);
        if(!render_font) debug_log("TTF_OpenFont failed: %s", TTF_GetError());
        else debug_log("font loaded: %s", path);
    } else {
        debug_log("pas de police trouvée, pas de texte");
    }
}

/* enregistre la surface partagée */
void render_set_screen(SDL_Surface *s) {
    screen = s;
    if(screen) {
        debug_log("screen défini %dx%d", screen->w, screen->h);
        ensure_font();
    } else {
        debug_log("screen mis à NULL");
        if(render_font) { TTF_CloseFont(render_font); render_font = NULL; }
    }
}

/* initialise le rendu si besoin */
void render_init() {
    if(screen) return;
    if(SDL_Init(SDL_INIT_VIDEO) < 0) {
        fprintf(stderr, "ERROR SDL_Init: %s\n", SDL_GetError());
        return;
    }
    screen = SDL_SetVideoMode(400, 600, 32, SDL_SWSURFACE);
    if(!screen) {
        fprintf(stderr, "ERROR SDL_SetVideoMode: %s\n", SDL_GetError());
        return;
    }
    ensure_font();
    debug_log("render_init fait");
}

void render_clear() {
    if(!screen) { debug_log("render_clear: pas d'écran"); return; }
    SDL_FillRect(screen, NULL, SDL_MapRGB(screen->format, 0,0,0));
}

/* dessine la grille de fond */
void render_grid_background() {
    if(!screen) return;
    int gw = GRID_WIDTH * 30;
    int gh = GRID_HEIGHT * 30;
    SDL_Rect bg = {0, 0, gw, gh};
    SDL_FillRect(screen, &bg, SDL_MapRGB(screen->format, 0,0,0));
    for(int y=0;y<=GRID_HEIGHT;y++){
        SDL_Rect h = {0, y*30, gw, 1};
        SDL_FillRect(screen, &h, SDL_MapRGB(screen->format, 36,36,36));
    }
    for(int x=0;x<=GRID_WIDTH;x++){
        SDL_Rect v = {x*30, 0, 1, gh};
        SDL_FillRect(screen, &v, SDL_MapRGB(screen->format, 36,36,36));
    }
}

/* dessine les blocs verrouillés */
void render_grid_blocks() {
    if(!screen) return;
    for(int y=0;y<GRID_HEIGHT;y++){
        for(int x=0;x<GRID_WIDTH;x++){
            if(grid[y][x].occupied){
                SDL_Rect r = { x*30 + 1, y*30 + 1, 28, 28 };
                SDL_FillRect(screen, &r, SDL_MapRGB(screen->format,
                    grid[y][x].color[0],
                    grid[y][x].color[1],
                    grid[y][x].color[2]));
            }
        }
    }
}

/* dessine la pièce courante */
void render_piece(Piece *p) {
    if(!screen || !p) return;
    for(int j=0;j<4;j++){
        for(int i=0;i<4;i++){
            if(p->shape[j][i]) {
                SDL_Rect r = { (p->x+i)*30 + 1, (p->y+j)*30 + 1, 28, 28 };
                SDL_FillRect(screen, &r, SDL_MapRGB(screen->format,
                    p->color[0], p->color[1], p->color[2]));
            }
        }
    }
}

/* score accessible (défini dans game.c) */
extern int score;

/* affiche le score en haut à droite (texte si police dispo) */
void render_score() {
    if(!screen) return;
    char buf[32];
    snprintf(buf, sizeof(buf), "%d", score);

    if(render_font) {
        SDL_Color white = {255,255,255,255};
        SDL_Surface *txt = TTF_RenderText_Blended(render_font, buf, white);
        if(txt) {
            SDL_Rect bg = { screen->w - txt->w - 18, 10, txt->w + 12, txt->h + 8 };
            SDL_FillRect(screen, &bg, SDL_MapRGB(screen->format, 50,50,50));
            SDL_Rect dst = { bg.x + 6, bg.y + 4, 0, 0 };
            SDL_BlitSurface(txt, NULL, screen, &dst);
            SDL_FreeSurface(txt);
            return;
        }
    }

    /* solution de secours graphique */
    int boxw = 80;
    int boxh = 36;
    SDL_Rect box = { screen->w - boxw - 10, 10, boxw, boxh };
    SDL_FillRect(screen, &box, SDL_MapRGB(screen->format, 50,50,50));
    int x = box.x + 8;
    int y = box.y + (box.h - 14)/2;
    for(size_t i=0;i<strlen(buf);i++) {
        SDL_Rect d = { x, y, 10, 14 };
        SDL_FillRect(screen, &d, SDL_MapRGB(screen->format, 230,230,230));
        x += 12;
    }
}

/* dessine bordure de la grille */
void render_border() {
    if(!screen) return;
    SDL_Rect btop = {0,0, GRID_WIDTH*30, 2}; SDL_FillRect(screen, &btop, SDL_MapRGB(screen->format,255,255,255));
    SDL_Rect bbot = {0, GRID_HEIGHT*30-2, GRID_WIDTH*30, 2}; SDL_FillRect(screen, &bbot, SDL_MapRGB(screen->format,255,255,255));
    SDL_Rect bleft = {0,0,2, GRID_HEIGHT*30}; SDL_FillRect(screen, &bleft, SDL_MapRGB(screen->format,255,255,255));
    SDL_Rect bright = {GRID_WIDTH*30-2,0,2, GRID_HEIGHT*30}; SDL_FillRect(screen, &bright, SDL_MapRGB(screen->format,255,255,255));
}

void render_present() {
    if(!screen) return;
    SDL_Flip(screen);
}

/* helper pour dessiner un bouton avec texte si police dispo */
static void draw_button(int x, int y, int w, int h, Uint8 r, Uint8 g, Uint8 b, const char *label) {
    if(!screen) return;
    SDL_Rect border = {x-3, y-3, w+6, h+6};
    SDL_FillRect(screen, &border, SDL_MapRGB(screen->format, 30,30,30));
    SDL_Rect rect = {x, y, w, h};
    SDL_FillRect(screen, &rect, SDL_MapRGB(screen->format, r,g,b));
    if(render_font && label && label[0]) {
        SDL_Color col = {255,255,255,255};
        SDL_Surface *s = TTF_RenderText_Blended(render_font, label, col);
        if(s) {
            SDL_Rect dst = { x + (w - s->w)/2, y + (h - s->h)/2, 0,0 };
            SDL_BlitSurface(s, NULL, screen, &dst);
            SDL_FreeSurface(s);
        }
    } else if(label && label[0]) {
        SDL_Rect lab = { x + (w/6), y + (h/2) - 6, w - (w/3), 10 };
        SDL_FillRect(screen, &lab, SDL_MapRGB(screen->format, 20,20,20));
    }
}

/* petit bouton MENU en haut à droite (coordonnées attendues par main.c) */
void render_draw_ingame_menu_button(void) {
    draw_button(310, 60, 80, 30, 70,70,70, "MENU");
}

/* overlay pause avec panneau centré et 2 boutons */
void render_draw_pause_overlay(void) {
    if(!screen) return;
    SDL_Surface *ov = SDL_CreateRGBSurface(SDL_SWSURFACE, screen->w, screen->h, 32,
                                           screen->format->Rmask, screen->format->Gmask,
                                           screen->format->Bmask, screen->format->Amask);
    if(ov) {
        SDL_FillRect(ov, NULL, SDL_MapRGB(ov->format, 0,0,0));
#if SDL_VERSION_ATLEAST(1,2,0)
        SDL_SetAlpha(ov, SDL_SRCALPHA, 160);
#endif
        SDL_BlitSurface(ov, NULL, screen, NULL);
        SDL_FreeSurface(ov);
    } else {
        SDL_Rect full = {0,0,screen->w,screen->h}; SDL_FillRect(screen, &full, SDL_MapRGB(screen->format,0,0,0));
    }

    SDL_Rect panel = {40, 120, 320, 320};
    SDL_FillRect(screen, &panel, SDL_MapRGB(screen->format, 40,40,40));
    SDL_Rect inner = {panel.x + 12, panel.y + 12, panel.w - 24, panel.h - 24};
    SDL_FillRect(screen, &inner, SDL_MapRGB(screen->format, 60,60,60));

    SDL_Rect title = { inner.x + 8, inner.y + 6, inner.w - 16, 36 };
    SDL_FillRect(screen, &title, SDL_MapRGB(screen->format, 25,120,200));
    if(render_font) {
        SDL_Color white = {255,255,255,255};
        SDL_Surface *t = TTF_RenderText_Blended(render_font, "PAUSE", white);
        if(t) {
            SDL_Rect dst = { title.x + (title.w - t->w)/2, title.y + (title.h - t->h)/2, 0,0 };
            SDL_BlitSurface(t, NULL, screen, &dst);
            SDL_FreeSurface(t);
        }
    }

    draw_button(120, 200, 160, 46, 90,170,90, "RESUME");
    draw_button(120, 260, 160, 46, 170,90,90, "MAIN MENU");

    debug_log("overlay pause dessiné; resume @ %d,%d", 120, 200);
}

/* fond décoratif pour le menu : petits tétrominos en motif */
void render_draw_menu_background(void) {
    if(!screen) return;
    /* dessine un pattern discret sur tout l'écran */
    const int cell = 12;
    for(int y = 0; y < screen->h; y += cell*3) {
        for(int x = 0; x < screen->w; x += cell*5) {
            /* pattern simple : petit 'T' et 'L' en gris clair */
            SDL_Rect p1 = { x + 1, y + 1, cell, cell };
            SDL_Rect p2 = { x + 1 + cell, y + 1, cell, cell };
            SDL_Rect p3 = { x + 1 + cell*2, y + 1, cell, cell };
            SDL_Rect p4 = { x + 1 + cell, y + 1 + cell, cell, cell };
            SDL_FillRect(screen, &p1, SDL_MapRGB(screen->format, 40,40,40));
            SDL_FillRect(screen, &p2, SDL_MapRGB(screen->format, 60,60,60));
            SDL_FillRect(screen, &p3, SDL_MapRGB(screen->format, 40,40,40));
            SDL_FillRect(screen, &p4, SDL_MapRGB(screen->format, 60,60,60));
        }
    }
}

/* affiche les high scores joliment (utilisé par menu) */
void render_draw_menu_highscores(int *scores, int count) {
    if(!screen) return;
    int boxw = 260;
    int boxh = 20 + count * 28;
    SDL_Rect box = { (screen->w - boxw)/2, 110, boxw, boxh };
    SDL_FillRect(screen, &box, SDL_MapRGB(screen->format, 30,30,30));
    SDL_Rect inner = { box.x + 8, box.y + 8, box.w - 16, box.h - 16 };
    SDL_FillRect(screen, &inner, SDL_MapRGB(screen->format, 50,50,50));

    /* titre */
    if(render_font) {
        SDL_Color white = {255,255,255,255};
        SDL_Surface *t = TTF_RenderText_Blended(render_font, "Meilleurs scores", white);
        if(t) {
            SDL_Rect dst = { inner.x + (inner.w - t->w)/2, inner.y - 6, 0, 0 };
            SDL_BlitSurface(t, NULL, screen, &dst);
            SDL_FreeSurface(t);
        }
    }

    /* contenu */
    for(int i = 0; i < count; i++) {
        char buf[64];
        snprintf(buf, sizeof(buf), "%d. %d", i+1, scores[i]);
        if(render_font) {
            SDL_Color white = {230,230,230,255};
            SDL_Surface *s = TTF_RenderText_Blended(render_font, buf, white);
            if(s) {
                SDL_Rect dst = { inner.x + 12, inner.y + i*28, 0, 0 };
                SDL_BlitSurface(s, NULL, screen, &dst);
                SDL_FreeSurface(s);
            }
        } else {
            SDL_Rect r = { inner.x + 12, inner.y + i*28, inner.w - 24, 22 };
            SDL_FillRect(screen, &r, SDL_MapRGB(screen->format, 80,80,80));
        }
    }
}

/* écran Game Over */
void render_draw_game_over(int final_score) {
    if(!screen) return;
    /* dim */
    SDL_Surface *ov = SDL_CreateRGBSurface(SDL_SWSURFACE, screen->w, screen->h, 32,
                                           screen->format->Rmask, screen->format->Gmask,
                                           screen->format->Bmask, screen->format->Amask);
    if(ov) {
        SDL_FillRect(ov, NULL, SDL_MapRGB(ov->format, 0,0,0));
#if SDL_VERSION_ATLEAST(1,2,0)
        SDL_SetAlpha(ov, SDL_SRCALPHA, 180);
#endif
        SDL_BlitSurface(ov, NULL, screen, NULL);
        SDL_FreeSurface(ov);
    }

    /* panneau central */
    int pw = 320, ph = 220;
    int px = (screen->w - pw)/2, py = (screen->h - ph)/2;
    SDL_Rect panel = { px, py, pw, ph };
    SDL_FillRect(screen, &panel, SDL_MapRGB(screen->format, 45,45,45));
    SDL_Rect inner = { px + 12, py + 12, pw - 24, ph - 24 };
    SDL_FillRect(screen, &inner, SDL_MapRGB(screen->format, 70,70,70));

    /* titre GAME OVER */
    if(render_font) {
        SDL_Color red = {230, 80, 80, 255};
        SDL_Surface *t = TTF_RenderText_Blended(render_font, "GAME OVER", red);
        if(t) {
            SDL_Rect dst = { inner.x + (inner.w - t->w)/2, inner.y + 8, 0, 0 };
            SDL_BlitSurface(t, NULL, screen, &dst);
            SDL_FreeSurface(t);
        }
        char buf[64];
        snprintf(buf, sizeof(buf), "Score : %d", final_score);
        SDL_Color white = {230,230,230,255};
        SDL_Surface *s = TTF_RenderText_Blended(render_font, buf, white);
        if(s) {
            SDL_Rect dst = { inner.x + (inner.w - s->w)/2, inner.y + 56, 0, 0 };
            SDL_BlitSurface(s, NULL, screen, &dst);
            SDL_FreeSurface(s);
        }
    } else {
        /* fallback: afficher rectangle score */
        SDL_Rect score_rect = { inner.x + 40, inner.y + 48, inner.w - 80, 24 };
        SDL_FillRect(screen, &score_rect, SDL_MapRGB(screen->format, 200,200,200));
    }

    /* boutons Retry / Main Menu (mêmes coords que pause) */
    /* Retry */
    SDL_Rect retry = { inner.x + (inner.w - 160)/2, inner.y + 96, 160, 46 };
    SDL_FillRect(screen, &retry, SDL_MapRGB(screen->format, 90,170,90));
    if(render_font) {
        SDL_Color black = {0,0,0,255};
        SDL_Surface *r = TTF_RenderText_Blended(render_font, "RETRY", black);
        if(r) {
            SDL_Rect dst = { retry.x + (retry.w - r->w)/2, retry.y + (retry.h - r->h)/2, 0, 0 };
            SDL_BlitSurface(r, NULL, screen, &dst);
            SDL_FreeSurface(r);
        }
    }
    /* Main Menu */
    SDL_Rect mm = { inner.x + (inner.w - 160)/2, inner.y + 156, 160, 46 };
    SDL_FillRect(screen, &mm, SDL_MapRGB(screen->format, 170,90,90));
    if(render_font) {
        SDL_Color black = {0,0,0,255};
        SDL_Surface *m = TTF_RenderText_Blended(render_font, "MAIN MENU", black);
        if(m) {
            SDL_Rect dst = { mm.x + (mm.w - m->w)/2, mm.y + (mm.h - m->h)/2, 0, 0 };
            SDL_BlitSurface(m, NULL, screen, &dst);
            SDL_FreeSurface(m);
        }
    }

    debug_log("game over dessiné score=%d", final_score);
}