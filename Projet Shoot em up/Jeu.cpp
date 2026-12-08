#include "Jeu.h"
#include "Background.h"
#include <algorithm>
#include <cmath>

void avancer(Jeu& jeu, float dx, float dy, float secondes) {
	constexpr float vitesse = 200.0f; 
	Rectangle& joueur = jeu.joueur;
	const float longueur = std::sqrt(dx * dx + dy * dy);
	if (longueur > 0.0f){
		joueur.x += dx / longueur * vitesse * secondes;
		joueur.y += dy / longueur * vitesse * secondes;
	}

	joueur.x = std::clamp(joueur.x, 0.0f, largeurfen - joueur.w);
	joueur.y = std::clamp(joueur.y, 0.0f, hauteurfen - joueur.h);
}