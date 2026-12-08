
#pragma once
#include "Affichage.h"
#include "Background.h"
#include <SDL3_image/SDL_image.h>
#include <array>
#include <string>

namespace {
    bool remplir(SDL_Renderer* rendu, const Rectangle& r,
        Uint8 rouge, Uint8 vert, Uint8 bleu)
    {
        const SDL_FRect zone{ r.x, r.y, r.w, r.h };
        return SDL_SetRenderDrawColor(rendu, rouge, vert, bleu, 255)
            && SDL_RenderFillRect(rendu, &zone);
    }
}
    bool dessiner(SDL_Renderer* rendu, Jeu& jeu, SDL_Texture* imagejoueur)
    {
        
        if (!SDL_SetRenderDrawColor(rendu, 33, 54, 80, 255) || !(rendu, jeu.centrejoueur(), static_cast<int>(jeu.joueur.x))) return false;
       
        const Point pos = jeu.centrejoueur();
        if (!SDL_SetRenderDrawColor(rendu, 255, 180, 65, 255)) return false;
        const float longueur = static_cast<float>(jeu.joueur.x);
		const float largeur = static_cast<float>(jeu.joueur.y);
        const SDL_FRect destination{
          
            
        };
        if (!SDL_RenderTexture(rendu, imagejoueur, nullptr, &destination)) return false;
  
    }

    int renderBackground(SDL_Renderer* rendu)
    {
        std::array<Calque, 3> calques{ {
          {"back.png", 0.30},
          {"buildings.png", 0.60}, {"front.png", 1.00}
      } };

        const char* base = SDL_GetBasePath();
        if (!base) {
            SDL_Log("Dossier du jeu : %s", SDL_GetError());
            return 1;
        }
        for (auto& plan : calques) {
            const std::string chemin = std::string(base) + "assets/" + plan.fichier;
            plan.texture = IMG_LoadTexture(rendu, chemin.c_str());
            SDL_SetTextureScaleMode(plan.texture, SDL_SCALEMODE_NEAREST);
            if (!plan.texture) {
                SDL_Log("Chargement de %s : %s", chemin.c_str(), SDL_GetError());
                return 1;
            }
        }
        double cameraX = 0;
        Uint64 precedent = SDL_GetTicksNS();
        for (;;) {
            SDL_Event e;
            while (SDL_PollEvent(&e)) {
                if (e.type == SDL_EVENT_QUIT ||
                    (e.type == SDL_EVENT_KEY_DOWN && e.key.scancode == SDL_SCANCODE_ESCAPE))
                    return 0;
            }
            const Uint64 maintenant = SDL_GetTicksNS();
            const double secondes = static_cast<double>(maintenant - precedent) / 1.0e9;
            precedent = maintenant;
            const bool* touches = SDL_GetKeyboardState(nullptr);
            const int direction = touches[SDL_SCANCODE_RIGHT] - touches[SDL_SCANCODE_LEFT];
            cameraX += direction * 200.0 * secondes;

            if (!SDL_RenderClear(rendu)) break;
            bool dessinOK = true;
            for (const auto& plan : calques) {
                if (!dessinerCalque(rendu, plan, cameraX)) {
                    dessinOK = false;
                    break;
                }
            }
            if (!dessinOK || !SDL_RenderPresent(rendu)) break;
            SDL_Delay(8);
        }
        SDL_Log("Dessin : %s", SDL_GetError());
        return 1;
    }
