#include "Patroller.hpp"


Patroller::Patroller(float x, float y)
    : Enemy(x, y) {}


void Patroller::update(float deltaTime) {
    if (alive == false) {
        return;
    }
    patrolHorizontally(deltaTime);
}
