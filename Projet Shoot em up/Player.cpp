

#include <iostream>
#include "Affichage.h"
#include "Background.h"
#include "Jeu.h"
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>


SDL_Texture* chargerImage(SDL_Renderer* rendu, const char* nom) {
    const char* base = SDL_GetBasePath();
    if (!base) {
        SDL_Log("Dossier du jeu : %s", SDL_GetError());
        return nullptr;
    }
    const std::string chemin = std::string(base) + "assets/" + nom;
    SDL_Texture* image = IMG_LoadTexture(rendu, chemin.c_str());
    if (!image) SDL_Log("Chargement de %s : %s", chemin.c_str(), SDL_GetError());
    return image;
}

int main()
{
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Initialisation : %s", SDL_GetError());
        return 1;
    }
    SDL_Window* fenetre = nullptr;
    SDL_Renderer* rendu = nullptr;
    if (!SDL_CreateWindowAndRenderer("CyberFunk",
        largeurfen, hauteurfen, 0, &fenetre, &rendu)) {
        SDL_Log("Fenetre : %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Texture* imagejoueur = chargerImage(rendu, "player_blue.png");
    if (!imagejoueur) {
        SDL_DestroyRenderer(rendu);
        SDL_DestroyWindow(fenetre);
        SDL_Quit();
        return 1;
    }

    Jeu jeu;
    Uint64 precedent = SDL_GetTicksNS();
    int enCours = true;
    while (enCours) {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_EVENT_QUIT ||
                (e.type == SDL_EVENT_KEY_DOWN && e.key.scancode == SDL_SCANCODE_ESCAPE))
                enCours = false;
        }
		if (!enCours) break;

        const Uint64 maintenant = SDL_GetTicksNS();
        const float dt = std::min((maintenant - precedent) / 1.0e9f, 0.05f);
        precedent = maintenant;
        const bool* touches = SDL_GetKeyboardState(nullptr);
        const float dx = touches[SDL_SCANCODE_RIGHT] - touches[SDL_SCANCODE_LEFT];
        const float dy = touches[SDL_SCANCODE_DOWN] - touches[SDL_SCANCODE_UP];
        avancer(jeu, dx, dy, dt);
    
		const int resultat = renderBackground(rendu);
		const int joueur = !dessiner(rendu, jeu, imagejoueur);
        SDL_DestroyRenderer(rendu);
        SDL_DestroyWindow(fenetre);
        SDL_Quit();
        return joueur;
    }
}