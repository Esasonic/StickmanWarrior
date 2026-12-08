#ifndef ENNEMIS_H
#define ENNEMIS_H

#include <SDL3/SDL.h>

void gerer_ennemis(SDL_Renderer *renderer, float joueur_x, float joueur_y, int largeur, int hauteur,
                   int punch_direction, int punch_frame, bool flamme_active, float flamme_x);

#endif
