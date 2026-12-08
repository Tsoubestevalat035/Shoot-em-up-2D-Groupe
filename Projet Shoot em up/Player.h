#pragma once
#include <SDL3/SDL.h>
#include <array>

class Player
{
	float x;
	float y;
	float vitesseX;
	float vitesseY;
	float largeur;
	float hauteur;
};

int RenderPlayer(SDL_Renderer* rendu);