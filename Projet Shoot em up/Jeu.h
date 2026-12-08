#pragma once
#include <array>
#include <cstddef>


struct Point {
	float x, y;
};

struct Rectangle {
    float x, y, w, h;
};

struct Jeu {
    Rectangle joueur{ 368, 268, 64, 64 };
	Point centrejoueur() const { return { joueur.x + joueur.w / 2, joueur.y + joueur.h / 2 }; }
    
   };

void avancer(Jeu& jeu, float dx, float dy, float secondes);