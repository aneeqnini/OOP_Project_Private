#include "Flyer.hpp"
#include <cmath>


Flyer::Flyer(float x, float y)
    : Enemy(x, y),
      baseY(y),
      amplitude(40.f),
      frequency(3.f),
      elapsed(0.f) {
    speed = 60.f;
}


void Flyer::update(float deltaTime) {
    if (alive == false) {
        return;
    }

    elapsed = elapsed + deltaTime;
    patrolHorizontally(deltaTime);

    // sin() goes between -1 and 1, so the flyer bobs up and down around baseY
    y = baseY + amplitude * std::sin(elapsed * frequency);
}
