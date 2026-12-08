#pragma once
#include <SDL3/SDL.h>
#include <array>

struct Calque {
	const char* fichier;
	double facteur;
	SDL_Texture* texture = nullptr;
};


bool dessinerCalque(SDL_Renderer* rendu, const Calque& plan, double cameraX);


constexpr int largeur = 800;
constexpr int hauteur = 600;
