
#include "Background.h"
#include <SDL3/SDL.h>


bool dessinerCalque(SDL_Renderer* rendu, const Calque& plan, double cameraX)
{

	double decalage = fmod(cameraX * plan.facteur, largeur);
	if (decalage < 0) decalage += largeur;
	SDL_FRect destination{ static_cast<float>(-decalage), 0 , largeur, hauteur };
	if (!SDL_RenderTexture(rendu, plan.texture, nullptr, &destination)) return false;
	destination.x += largeur;
	return SDL_RenderTexture(rendu, plan.texture, nullptr, &destination);
}