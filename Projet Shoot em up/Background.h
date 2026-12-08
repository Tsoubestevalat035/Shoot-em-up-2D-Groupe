#pragma once
#include <SDL3/SDL.h>
#include <vector>

struct Calque {
	const char* fichier;
	double facteur;
	SDL_Texture* texture = nullptr;
};

bool dessinerCalque(SDL_Renderer* rendu, const Calque& plan, double cameraX);

constexpr int largeurfen = 1280;
constexpr int hauteurfen = 720;