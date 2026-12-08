#include "include/ennemis.h"
#include "include/stickman.h"

typedef struct
{
    float x;
    int vie;
    bool actif;
    Uint64 coup_debut;
    Uint64 derniere_blessure;
} Ennemi;

static Ennemi ennemis[10];
static int vie_joueur = 100;
static Uint64 dernier_temps = 0;
static Uint64 derniere_apparition = 0;

static void barre_de_vie(SDL_Renderer *renderer, float x, float y, float largeur, float hauteur, int vie)
{
    SDL_FRect fond = {x, y, largeur, hauteur};
    SDL_FRect plein = {x, y, largeur * SDL_max(vie, 0) / 100.0f, hauteur};
    SDL_SetRenderDrawColor(renderer, 120, 0, 0, 255);
    SDL_RenderFillRect(renderer, &fond);
    SDL_SetRenderDrawColor(renderer, 0, 200, 0, 255);
    SDL_RenderFillRect(renderer, &plein);
}

void gerer_ennemis(SDL_Renderer *renderer, float joueur_x, float joueur_y, int largeur, int hauteur,
                   int punch_direction, int punch_frame, bool flamme_active, float flamme_x)
{
    Uint64 maintenant = SDL_GetTicks();
    if (dernier_temps == 0)
    {
        dernier_temps = maintenant;
        derniere_apparition = maintenant;
    }
    float dt = (float)(maintenant - dernier_temps);
    dernier_temps = maintenant;

    if (vie_joueur <= 0)
    {
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_SetRenderScale(renderer, 4.0f, 4.0f);
        SDL_RenderDebugText(renderer, (largeur / 2.0f - 144.0f) / 4.0f, hauteur * 0.1f, "GAME OVER");
        SDL_SetRenderScale(renderer, 1.0f, 1.0f);
        return;
    }

    if (maintenant - derniere_apparition >= 2000)
    {
        derniere_apparition = maintenant;
        for (int i = 0; i < 10; i++)
        {
            if (!ennemis[i].actif)
            {
                ennemis[i] = (Ennemi){SDL_rand(2) == 0 ? -50.0f : largeur + 50.0f, 100, true, 0, 0};
                break;
            }
        }
    }

    for (int i = 0; i < 10; i++)
    {
        Ennemi *e = &ennemis[i];
        if (!e->actif) continue;

        float distance = joueur_x - e->x;
        int direction = distance > 0 ? 1 : -1;

        if (SDL_fabsf(distance) > 60.0f)
        {
            e->x += direction * 0.08f * dt;
        }
        else if (maintenant - e->coup_debut >= 1000)
        {
            e->coup_debut = maintenant;
            vie_joueur -= 10;
        }

        if (maintenant - e->derniere_blessure >= 400)
        {
            if (punch_frame == 2 && punch_direction * distance < 0 && SDL_fabsf(distance) < 90.0f)
            {
                e->vie -= 25;
                e->derniere_blessure = maintenant;
            }
            if (flamme_active && SDL_fabsf(flamme_x - e->x) < 50.0f)
            {
                e->vie -= 50;
                e->derniere_blessure = maintenant;
            }
        }

        if (e->vie <= 0)
        {
            e->actif = false;
            continue;
        }

        Uint64 temps = maintenant - e->coup_debut;
        int frame = 0;
        if (temps < 100) frame = 1;
        else if (temps < 200) frame = 2;
        else if (temps < 300) frame = 3;

        render_stickman(renderer, e->x, joueur_y, frame != 0 ? direction : 0, frame);

        SDL_FRect tete = {e->x - 15.0f, joueur_y - 30.0f, 30.0f, 30.0f};
        SDL_SetRenderDrawColor(renderer, 200, 30, 30, 255);
        SDL_RenderFillRect(renderer, &tete);

        barre_de_vie(renderer, e->x - 25.0f, joueur_y - 45.0f, 50.0f, 6.0f, e->vie);
    }

    barre_de_vie(renderer, 20.0f, 20.0f, 300.0f, 20.0f, vie_joueur);
}
