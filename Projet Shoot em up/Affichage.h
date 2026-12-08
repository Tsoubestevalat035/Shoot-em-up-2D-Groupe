#pragma once
#include "Background.h"
#include "Jeu.h"
#include <SDL3/SDL.h>


bool dessiner(SDL_Renderer* rendu, Jeu& jeu, SDL_Texture* image);
int renderBackground(SDL_Renderer* rendu);