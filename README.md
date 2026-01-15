# Tetris en C avec SDL

## Description
Un jeu Tetris classique développé en langage C avec la bibliothèque SDL pour les graphismes. Le projet inclut un système de sac aléatoire, un menu interactif, une sauvegarde des scores et une interface graphique complète.

## Structure du projet
```
PROJET EN C/
├── assets/                    # Ressources (polices, etc.)
├── src/                       # Code source
│   ├── include/               # Fichiers d'en-tête
│   │   ├── game.h
│   │   ├── grid.h
│   │   ├── pieces.h
│   │   └── render.h
│   ├── game.c                 # Logique principale du jeu
│   ├── grid.c                 # Gestion de la grille
│   ├── main.c                 # Point d'entrée
│   ├── menu.c                 # Système de menu
│   ├── pieces.c               # Définition des pièces
│   └── render.c               # Rendu graphique
├── .gitignore                 # Fichiers ignorés par Git
├── libfreetype-6.dll          # DLL Freetype
├── Makefile                   # Script de compilation
├── README.md                  # Ce fichier
├── SDL.dll                    # DLL SDL principale
├── SDL_ttf.dll                # DLL SDL TTF
├── tetris.exe                 # Exécutable (généré)
└── zlib1.dll                  # DLL Zlib
```

## Installation et compilation

### Prérequis
- **Windows** avec environnement MinGW (MSYS2 recommandé)
- **GCC** (via MinGW)
- **Bibliothèques SDL** installées dans C:/msys64/mingw64/

### Compilation
1. Ouvrir un terminal MSYS2 MinGW 64-bit
2. Naviguer vers le dossier du projet :
   ```bash
   cd /chemin/vers/PROJET_EN_C
   ```
3. Compiler le projet :
   ```bash
   make
   ```
   Ou pour compiler et lancer directement :
   ```bash
   make run
   ```

### Compilation manuelle
Si vous n'avez pas `make` :
```bash
gcc -IC:/msys64/mingw64/include/SDL -Wall -o tetris.exe src/*.c -LC:/msys64/mingw64/lib -lmingw32 -lSDLmain -lSDL -lSDL_ttf -mwindows
```

## Fonctionnalités

### Système de jeu
- **7 pièces Tetris classiques** (I, O, T, L, J, S, Z)
- **Grille 10×20** standard
- **Système de rotation** avec vérification des collisions
- **Niveaux progressifs** avec augmentation de la vitesse
- **Lignes complètes** qui disparaissent avec mise à jour du score

### Système de sac (Bag System)
- Distribution aléatoire équilibrée des pièces
- Garantie qu'une même pièce ne peut pas apparaître deux fois de suite
- Réinitialisation automatique lorsque les 7 pièces ont été utilisées

### Interface graphique
- **Menu principal** avec navigation au clavier
- **Affichage de la prochaine pièce**
- **Score et niveau** visibles en temps réel
- **Grille colorée** avec chaque pièce ayant sa propre couleur
- **Polices TTF** pour un rendu texte de qualité

### Sauvegarde
- **Sauvegarde automatique** des meilleurs scores dans des fichiers texte
- **Chargement** des scores au démarrage du jeu
- **Format texte simple** facilement lisible et modifiable

### Contrôles
| Touche | Action |
|--------|--------|
| **← →** | Déplacer la pièce horizontalement |
| **↓** | Accélérer la descente |
| **Espace** | Faire tourner la pièce |
| **P** | Mettre en pause le jeu |
| **Échap** | Quitter vers le menu |
| **Entrée** | Sélectionner dans le menu |

## Détails techniques

### Architecture du code
- **Modulaire** : Séparation claire des responsabilités entre les fichiers
- **Headers protecteurs** : `#ifndef/#define` pour éviter les inclusions multiples
- **Makefile** : Compilation automatisée avec gestion des dépendances

### Gestion des pièces
Chaque pièce est définie comme une structure contenant :
- Une matrice 4×4 représentant sa forme
- Une couleur associée (SDL_Color)
- Une position sur la grille

### Gestion de la grille
- Tableau 2D de 20×10 cases
- Chaque case contient une couleur (0 si vide)
- Vérification des collisions par superposition de matrices

### Rendu graphique
- Utilisation de **SDL** pour le rendu fenêtré
- **SDL_ttf** pour l'affichage du texte
- Calcul dynamique des positions et tailles
- Mise à jour seulement des zones modifiées

### Système de sauvegarde
- Format simple : `score|nom|date`
- Fichier `scores.txt` dans le dossier d'exécution
- Tri automatique des meilleurs scores

## Commandes Makefile

| Commande | Action |
|----------|--------|
| `make` | Compile le projet et copie les DLLs nécessaires |
| `make run` | Compile et lance le jeu immédiatement |
| `make clean` | Supprime l'exécutable et les DLLs copiées |
| `make fresh` | Nettoie et recompile entièrement |

## Dépendances
Les DLLs suivantes doivent être présentes (automatiquement copiées par le Makefile) :
- **SDL.dll** : Bibliothèque graphique principale
- **SDL_ttf.dll** : Extension SDL pour les polices TTF
- **libfreetype-6.dll** : Moteur de rendu de polices
- **zlib1.dll** : Compression pour les polices

## Portabilité
Bien que compilé pour Windows dans cette configuration, le code est conçu pour être portable :
- Utilisation de chemins relatifs
- Abstraction des appels système
- Code C standard (C99)

## Développement
Projet développé par Rayan et Alexis dans le cadre du cours de Langage C en 2ème année d'école d'ingénieur informatique.

## Licence
Projet académique - Rayan - Bouchama - © 2025
