#ifndef LANDING_PAGE_H
#define LANDING_PAGE_H

#include <SDL3/SDL.h>

void afficher_landing_page(SDL_Renderer *renderer, SDL_Window *window, int largeur, int hauteur);
int clic_landing_page(float x, float y, SDL_Window *window, int largeur, int hauteur);
void retour_landing_page(void);
void fermer_landing_page(void);

#endif
