# SOUTENANCE — Exposé du code (version élève) — mise à jour

Ce document complète l'explication précédente avec les nouveautés : écran "Game Over", amélioration de l'affichage du score dans le menu principal et fond décoratif Tetris dans le menu.

---

## Nouveautés résumé
- Écran "Game Over" affiché quand une nouvelle pièce ne peut pas apparaître.
- Boutons "RETRY" et "MAIN MENU" sur l'écran Game Over.
- Amélioration de l'affichage des meilleurs scores dans le menu principal.
- Fond décoratif (pattern de tétrominos) pour le menu principal.
- Meilleure gestion des retours du menu (menu renvoie 0 = play, -1 = quitter).

---

## Fichiers modifiés / ajoutés (court résumé)
- src/game.c
  - Ajout de la variable globale `int game_over`.
  - Lorsqu'une nouvelle pièce ne peut pas apparaître, `game_over = 1` (au lieu de reset automatique).
  - `game_update()` ignore les mises à jour si `game_over == 1`.
  - `game_init()` réinitialise `game_over = 0`.

- src/main.c
  - Gestion des événements adaptée :
    - Si `game_over == 1`, les clics sur les boutons Game Over sont gérés (Retry / Main Menu).
    - Retry : appelle `game_init()` et relance la partie.
    - Main Menu : appelle `menu_show()` ; si menu renvoie -1 -> on quitte l'application proprement.
  - Affichage : si `game_over` on appelle `render_draw_game_over(score)` avant le flip.
  - Pause / overlay restent compatibles avec l'écran Game Over.

- src/render.c / src/include/render.h
  - Nouvelles fonctions :
    - `render_draw_game_over(int final_score)` : dessine panneau central, titre, score et boutons Retry / Main Menu.
    - `render_draw_menu_background()` : dessine un motif discret de tétrominos pour le menu.
    - `render_draw_menu_highscores(int *scores, int count)` : boîte stylée pour afficher les meilleurs scores.
  - `render_score()` conserve son rôle (affichage en haut à droite) et est toujours appelé depuis `main.c`.

- src/menu.c
  - Utilise `render_draw_menu_background()` pour le fond.
  - Remplace l'affichage brut des scores par `render_draw_menu_highscores(scores, 3)` pour un rendu plus propre.
  - Bouton Quit dans le menu renvoie -1 ; menu_show renvoie 0 quand on choisit PLAY.
  - Titre + zone de saisie restent inchangés, mais l'UI globale est plus lisible.

---

## Détails techniques utiles pour l'oral

- Déclenchement du Game Over
  - Quand on verrouille une pièce et qu'ensuite `piece_generate()` renvoie une pièce qui ne peut pas être posée (collision immédiate), on passe en état `game_over = 1`.
  - Le jeu arrête les updates mais laisse la grille visible (permet au joueur de voir l'état final).

- Hitboxes (coordonnées) boutons Game Over
  - Le panneau central mesure 320×220 (pw=320, ph=220) et est centré.
  - Calcul utilisé dans main.c :
    - px = (screen->w - pw) / 2
    - py = (screen->h - ph) / 2
    - bx = px + 12 + (pw - 24 - 160) / 2  (x de gauche des boutons)
    - Retry : rectangle [bx, retry_y] avec retry_y = py + 12 + 96, taille 160×46
    - Main Menu : rectangle [bx, mm_y] avec mm_y = py + 12 + 156, taille 160×46

- Flux au clic Main Menu depuis Game Over ou Pause
  - `menu_show()` est une fonction bloquante qui retourne :
    - 0 -> l'utilisateur a lancé PLAY ; main appelle `game_init()` pour démarrer une nouvelle partie.
    - -1 -> l'utilisateur a quitté (QUIT) ; main termine la boucle `running = 0` et ferme proprement.

- Affichage des scores dans le menu
  - `render_draw_menu_highscores()` dessine une boîte centrée et le titre "Meilleurs scores".
  - Les scores sont lus depuis `scores.txt` (même mécanique existante) et passés à la fonction pour affichage.

- Fond décoratif du menu
  - `render_draw_menu_background()` dessine un pattern discret fait de petits blocs (simples formes T/L) répétées pour un effet "Tetris" en arrière-plan sans gêner la lisibilité.

---

## Démonstration (procédure pas-à-pas)
1. Compiler :
   - Ouvrir MSYS2 / Git Bash
   - cd "c:\Users\alexi\OneDrive - Reseau-GES\Bureau\ESGI 2\Language C\projet-tetris-c"
   - make fresh
2. Lancer le jeu : ./tetris.exe
3. Menu principal :
   - Voir le fond Tetris discret.
   - Voir la boîte "Meilleurs scores" si affichée (bouton Scores).
4. Jouer jusqu'à perdre :
   - Le jeu passe en état Game Over et affiche le panneau central.
   - Cliquer RETRY : la partie redémarre.
   - Cliquer MAIN MENU : ouvre le menu principal ; si on clique QUIT dans le menu, l'application se ferme.
5. Tester pause :
   - En jeu, ouvrir le menu pause (bouton MENU).
   - Vérifier Resume / Main Menu (Main Menu ouvre le menu principal et agit comme ci‑dessus).

---

## Points à préparer pour la soutenance (questions probables)
- Pourquoi stocker scores en texte simple ? (simplicité / temps)
- Pourquoi ne pas faire d'animations longues sur Game Over ? (priorité lisibilité + simplicité SDL 1.2)
- Comment étendre le système de scores ? (trier, conserver top N, stock JSON/binaire)
- Comment améliorer le rendu ? (passer à SDL2, textures, alpha blending avancé, animations)

---

## Dépannage rapide
- Si le texte n'apparaît pas : vérifier que la police Windows existe aux chemins C:/Windows/Fonts/arial.ttf ou DejaVuSans.ttf ; sinon TTF n'affichera pas le texte (fallback graphique utilisé).
- Si l'écran Game Over ne réagit pas aux clics : vérifier que l'on clique bien dans la zone calculée (cf. hitboxes ci‑dessus).
- Si le menu renvoie au jeu au lieu de fermer : vérifier que `menu_show()` renvoie -1 quand on clique QUIT (ouvrir src/menu.c pour vérifier le code de retour).
