
#include "Background.h"
#include "Affichage.h"
#include <SDL3/SDL.h>


bool dessinerCalque(SDL_Renderer* rendu, const Calque& plan,double cameraX)
{
	double decalage = fmod(cameraX * plan.facteur, largeurfen);
	if (decalage < 0) decalage += largeurfen;
	SDL_FRect destination{ static_cast<float>(-decalage), 0 , largeurfen, hauteurfen };
	if (!SDL_RenderTexture(rendu, plan.texture, nullptr, &destination)) return false;
	destination.x += largeurfen;
	return SDL_RenderTexture(rendu, plan.texture, nullptr, &destination);
}