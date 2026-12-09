#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include "include/player.h"
#include "include/stickman.h"
#include "include/landing_page.h"
#include "include/ennemis.h"

static SDL_Window *window = NULL;
SDL_Renderer *first_context;

int wScreen, hScreen;
float stickman_x;
float stickman_y;
static bool go_right = false;
static bool go_left = false;
static bool jeu_commence = false;

static int punch_direction = 0;
static Uint64 punch_start = 0;
static int initialized = 0;

static SDL_Texture *flamme = NULL;
static bool attaque_active = false;
static Uint64 attaque_debut = 0;
static float attaque_x = 0;
static float attaque_y = 0;
static int attaque_direction = 1;
static int direction_joueur = 1;

Player player;

SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[])
{
    SDL_SetAppMetadata("StickmanWarrior", "1", "ESGI_HOMEWORK");
    if (!SDL_Init(SDL_INIT_VIDEO)) return SDL_APP_FAILURE;

    window = SDL_CreateWindow("StickmanWarrior", 500, 500, SDL_WINDOW_FULLSCREEN);
    if (!window) return SDL_APP_FAILURE;

    first_context = SDL_CreateRenderer(window, NULL);
    if (!first_context) return SDL_APP_FAILURE;

    initPlayer(&player);

    SDL_Surface *image = SDL_LoadSurface("assets/flamme.png");
    if (image != NULL)
    {
        SDL_SetSurfaceColorKey(image, true, SDL_MapSurfaceRGB(image, 0, 0, 0));
        flamme = SDL_CreateTextureFromSurface(first_context, image);
        SDL_DestroySurface(image);
        if (flamme == NULL)
            SDL_Log("Impossible de creer la texture de flamme : %s", SDL_GetError());
    }
    else
    {
        SDL_Log("Impossible de charger assets/flamme.png : %s", SDL_GetError());
    }

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void *appstate)
{
    SDL_GetCurrentRenderOutputSize(first_context, &wScreen, &hScreen);

    if (initialized < 10)
    {
        stickman_x = wScreen / 2.0f;
        stickman_y = hScreen / 2.0f;
        initialized++;
    }

    if (!jeu_commence)
    {
        afficher_landing_page(first_context, window, wScreen, hScreen);
        SDL_RenderPresent(first_context);
        return SDL_APP_CONTINUE;
    }

    SDL_SetRenderDrawColor(first_context, 0, 0, 0, 255);
    SDL_RenderClear(first_context);

    if (go_right) stickman_x += 0.1;
    if (go_left) stickman_x -= 0.1;

    int walk_frame = 0;

if(go_right || go_left){
    walk_frame = (SDL_GetTicks() / 200) % 2 + 1;
}
    int punch_frame = 0;
    if (punch_direction != 0)
    {
        Uint64 temps = SDL_GetTicks() - punch_start;
        if (temps < 100) punch_frame = 1;
        else if (temps < 200) punch_frame = 2;
        else if (temps < 300) punch_frame = 3;
        else punch_direction = 0;
    }

render_stickman(first_context, stickman_x, stickman_y, punch_direction, punch_frame, walk_frame);
    if (attaque_active)
    {
        Uint64 temps = SDL_GetTicks() - attaque_debut;
        if (temps >= 800)
        {
            attaque_active = false;
        }
        else if (flamme != NULL)
        {
            SDL_FRect source = {550.0f, 160.0f, 380.0f, 490.0f};
            SDL_FRect position = {
                attaque_x + attaque_direction * (float)temps * 0.5f - 70.0f,
                attaque_y - 95.0f,
                140.0f,
                190.0f
            };
            SDL_RenderTexture(first_context, flamme, &source, &position);
        }
    }

    float flamme_x = attaque_x + attaque_direction * (float)(SDL_GetTicks() - attaque_debut) * 0.5f;
    gerer_ennemis(first_context, stickman_x, stickman_y, wScreen, hScreen, punch_direction, punch_frame, attaque_active, flamme_x);

    SDL_RenderPresent(first_context);
    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event)
{
    if (event->type == SDL_EVENT_QUIT) return SDL_APP_SUCCESS;

    if (!jeu_commence && event->type == SDL_EVENT_MOUSE_BUTTON_DOWN &&
        event->button.button == SDL_BUTTON_LEFT)
    {
        if (SDL_ConvertEventToRenderCoordinates(first_context, event))
        {
            int action = clic_landing_page(event->button.x, event->button.y, window, wScreen, hScreen);
            if (action == 1) jeu_commence = true;
            if (action == 2) return SDL_APP_SUCCESS;
        }
    }

    if (event->type == SDL_EVENT_KEY_DOWN && event->key.key == SDLK_ESCAPE)
    {
        if (!jeu_commence)
        {
            retour_landing_page();
            return SDL_APP_CONTINUE;
        }
        return SDL_APP_SUCCESS;
    }

    if (!jeu_commence) return SDL_APP_CONTINUE;

    if (event->type == SDL_EVENT_KEY_DOWN)
    {
        if (event->key.key == SDLK_D)
        {
            go_right = true;
            direction_joueur = 1;
        }
        if (event->key.key == SDLK_Q)
        {
            go_left = true;
            direction_joueur = -1;
        }
        if (event->key.key == SDLK_A && punch_direction == 0)
        {
            punch_direction = -1;
            punch_start = SDL_GetTicks();
        }
        if (event->key.key == SDLK_E && punch_direction == 0)
        {
            punch_direction = 1;
            punch_start = SDL_GetTicks();
        }
        if (event->key.key == SDLK_F && !event->key.repeat && !attaque_active && flamme != NULL)
        {
            attaque_active = true;
            attaque_debut = SDL_GetTicks();
            attaque_direction = direction_joueur;
            attaque_x = stickman_x + attaque_direction * 70.0f;
            attaque_y = stickman_y;
        }
    }

    if (event->type == SDL_EVENT_KEY_UP)
    {
        if (event->key.key == SDLK_D) go_right = false;
        if (event->key.key == SDLK_Q) go_left = false;
    }

    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *appstate, SDL_AppResult result)
{
    fermer_landing_page();
    if (flamme != NULL) SDL_DestroyTexture(flamme);
    if (first_context != NULL) SDL_DestroyRenderer(first_context);
    if (window != NULL) SDL_DestroyWindow(window);
}
