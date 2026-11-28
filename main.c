
#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include "include/player.h"
#include "include/stickman.h"
#include "include/landing_page.h"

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

int initialized = 0;

Player player;

SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[])
{
    SDL_SetAppMetadata("StickmanWarrior", "1", "ESGI_HOMEWORK");

    if (!SDL_Init(SDL_INIT_VIDEO))
        return SDL_APP_FAILURE;

    window = SDL_CreateWindow("StickmanWarrior", 500, 500, SDL_WINDOW_FULLSCREEN);
    first_context = SDL_CreateRenderer(window, NULL);

    initPlayer(&player);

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

    if (go_right) stickman_x += 1;
    if (go_left) stickman_x -= 1;

    int punch_frame = 0;

    if (punch_direction != 0)
    {
        Uint64 punch_time = SDL_GetTicks() - punch_start;

        if (punch_time < 100)
        {
            punch_frame = 1;
        }
        else if (punch_time < 200)
        {
            punch_frame = 2;
        }
        else if (punch_time < 300)
        {
            punch_frame = 3;
        }
        else
        {
            punch_direction = 0;
        }
    }

    render_stickman(first_context, stickman_x, stickman_y, punch_direction, punch_frame);

    SDL_RenderPresent(first_context);

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event)
{
    if (event->type == SDL_EVENT_QUIT)
        return SDL_APP_SUCCESS;

    if (!jeu_commence && event->type == SDL_EVENT_MOUSE_BUTTON_DOWN &&
        event->button.button == SDL_BUTTON_LEFT)
    {
        if (SDL_ConvertEventToRenderCoordinates(first_context, event))
        {
            int action = clic_landing_page(event->button.x, event->button.y, window, wScreen, hScreen);

            if (action == 1)
                jeu_commence = true;

            if (action == 2)
                return SDL_APP_SUCCESS;
        }
    }

    if (event->type == SDL_EVENT_KEY_DOWN &&
        event->key.key == SDLK_ESCAPE)
    {
        if (!jeu_commence)
        {
            retour_landing_page();
            return SDL_APP_CONTINUE;
        }

        return SDL_APP_SUCCESS;
    }

    if (!jeu_commence)
        return SDL_APP_CONTINUE;

    if (event->type == SDL_EVENT_KEY_DOWN)
    {
        if (event->key.key == SDLK_D) go_right = true;
        if (event->key.key == SDLK_Q) go_left = true;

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
    SDL_DestroyRenderer(first_context);
    SDL_DestroyWindow(window);
}
