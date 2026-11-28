#include "landing_page.h"
#include <string.h>

static SDL_Texture *fond = NULL;
static int page = 0;

static SDL_FRect bouton(int largeur, int hauteur, int numero)
{
    SDL_FRect b = {(largeur - 340.0f) / 2.0f, hauteur * 0.40f + numero * 68.0f, 340.0f, 55.0f};
    return b;
}

static void texte_centre(SDL_Renderer *renderer, const char *texte, float x, float y, float taille)
{
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_SetRenderScale(renderer, taille, taille);
    SDL_RenderDebugText(renderer, (x - strlen(texte) * 4.0f * taille) / taille, y / taille, texte);
    SDL_SetRenderScale(renderer, 1.0f, 1.0f);
}

static void dessiner_bouton(SDL_Renderer *renderer, int largeur, int hauteur, int numero, const char *texte)
{
    SDL_FRect b = bouton(largeur, hauteur, numero);
    SDL_SetRenderDrawColor(renderer, 150, 40, 50, 255);
    SDL_RenderFillRect(renderer, &b);
    texte_centre(renderer, texte, largeur / 2.0f, b.y + 18.0f, 2.0f);
}

void afficher_landing_page(SDL_Renderer *renderer, SDL_Window *window, int largeur, int hauteur)
{
    SDL_SetRenderDrawColor(renderer, 15, 18, 28, 255);
    SDL_RenderClear(renderer);

    if (fond == NULL)
    {
        SDL_Surface *image = SDL_LoadSurface("assets/fond.png");
        if (image != NULL)
        {
            fond = SDL_CreateTextureFromSurface(renderer, image);
            SDL_DestroySurface(image);
        }
    }

    if (fond != NULL)
        SDL_RenderTexture(renderer, fond, NULL, NULL);

    if (page == 0)
    {
        texte_centre(renderer, "STICKMAN WARRIOR", largeur / 2.0f, hauteur * 0.22f, 3.0f);
        dessiner_bouton(renderer, largeur, hauteur, 0, "JOUER");
        dessiner_bouton(renderer, largeur, hauteur, 1, "OPTIONS");
        dessiner_bouton(renderer, largeur, hauteur, 2, "COMMANDES");
        dessiner_bouton(renderer, largeur, hauteur, 3, "QUITTER");
    }
    else if (page == 1)
    {
        texte_centre(renderer, "OPTIONS", largeur / 2.0f, hauteur * 0.22f, 3.0f);
        if (SDL_GetWindowFlags(window) & SDL_WINDOW_FULLSCREEN)
            dessiner_bouton(renderer, largeur, hauteur, 0, "PLEIN ECRAN : OUI");
        else
            dessiner_bouton(renderer, largeur, hauteur, 0, "PLEIN ECRAN : NON");
        dessiner_bouton(renderer, largeur, hauteur, 1, "RETOUR");
    }
    else if (page == 2)
    {
        texte_centre(renderer, "COMMANDES", largeur / 2.0f, hauteur * 0.22f, 3.0f);
        texte_centre(renderer, "Q : GAUCHE", largeur / 2.0f, hauteur * 0.40f, 2.0f);
        texte_centre(renderer, "D : DROITE", largeur / 2.0f, hauteur * 0.49f, 2.0f);
        texte_centre(renderer, "ECHAP : QUITTER", largeur / 2.0f, hauteur * 0.58f, 2.0f);
        dessiner_bouton(renderer, largeur, hauteur, 3, "RETOUR");
    }
}

static bool clic_bouton(float x, float y, SDL_FRect b)
{
    return x >= b.x && x <= b.x + b.w && y >= b.y && y <= b.y + b.h;
}

int clic_landing_page(float x, float y, SDL_Window *window, int largeur, int hauteur)
{
    if (page == 0)
    {
        if (clic_bouton(x, y, bouton(largeur, hauteur, 0))) return 1;
        if (clic_bouton(x, y, bouton(largeur, hauteur, 1))) page = 1;
        if (clic_bouton(x, y, bouton(largeur, hauteur, 2))) page = 2;
        if (clic_bouton(x, y, bouton(largeur, hauteur, 3))) return 2;
    }
    else if (page == 1)
    {
        if (clic_bouton(x, y, bouton(largeur, hauteur, 0)))
        {
            bool plein_ecran = (SDL_GetWindowFlags(window) & SDL_WINDOW_FULLSCREEN) != 0;
            SDL_SetWindowFullscreen(window, !plein_ecran);
        }
        if (clic_bouton(x, y, bouton(largeur, hauteur, 1))) page = 0;
    }
    else if (page == 2)
    {
        if (clic_bouton(x, y, bouton(largeur, hauteur, 3))) page = 0;
    }
    return 0;
}

void retour_landing_page(void)
{
    page = 0;
}

void fermer_landing_page(void)
{
    if (fond != NULL)
        SDL_DestroyTexture(fond);
}
