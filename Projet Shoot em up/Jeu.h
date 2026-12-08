#pragma once
#include <array>
#include <cstddef>


struct Rectangle {
    float x, y, w, h;
};

struct Jeu {
    Rectangle joueur{ 368, 268, 64, 64 };
    
   };

void avancer(Jeu& jeu, float dx, float dy, float secondes);