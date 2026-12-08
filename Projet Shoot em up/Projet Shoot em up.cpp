// Projet Shoot em up.cpp : Ce fichier contient la fonction 'main'. L'exécution du programme commence et se termine à cet endroit.
//

#include <iostream>
#include "Affichage.h"
#include "Background.h"
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

int main()
{
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Initialisation : %s", SDL_GetError());
        return 1;
    }
    SDL_Window* fenetre = nullptr;
    SDL_Renderer* rendu = nullptr;
    if (!SDL_CreateWindowAndRenderer("CyberFunk",
        largeur, hauteur, 0, &fenetre, &rendu)) {
        SDL_Log("Fenetre : %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    const int resultat = renderBackground(rendu);
    SDL_DestroyRenderer(rendu);
    SDL_DestroyWindow(fenetre);
    SDL_Quit();
    return resultat;
}