#include "Player.h"
#include <SDL3/SDL.h>


int RenderPlayer(SDL_Renderer* rendu)
{
	SDL_RenderPresent(rendu);
	SDL_SetRenderDrawColor(rendu, 255, 0, 0, 255);
	return 0;
}