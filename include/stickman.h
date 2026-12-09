
#ifndef STICKMAN_H
#define STICKMAN_H

#include <SDL3/SDL.h>

void render_stickman(SDL_Renderer *renderer, float x, float y, int punch_direction, int punch_frame, int walk_frame);

#endif
