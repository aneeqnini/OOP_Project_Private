#include "Enemy.hpp"

using namespace sf;


Enemy::Enemy(float x, float y)
    : GameObject(x, y, 32.f, 32.f),
      speed(80.f),
      direction(1),
      minX(x - 100.f),
      maxX(x + 100.f),
      alive(true) {}


// walks left and right, turning around at minX and maxX
void Enemy::patrolHorizontally(float deltaTime) {
    x = x + speed * direction * deltaTime;

    if (x < minX) {
        x = minX;
        direction = 1;
    }

    if (x + width > maxX) {
        x = maxX - width;
        direction = -1;
    }
}


void Enemy::draw(RenderWindow &window) {
    if (alive == false) {
        return;
    }

    RectangleShape body({width, height});
    body.setPosition({x, y});
    body.setFillColor(Color(140, 220, 60));
    body.setOutlineColor(Color(40, 90, 20));
    body.setOutlineThickness(-2.f);
    window.draw(body);

    RectangleShape eye({6.f, 6.f});
    eye.setFillColor(Color::White);
    eye.setPosition({x + 7.f, y + 8.f});
    window.draw(eye);
    eye.setPosition({x + 19.f, y + 8.f});
    window.draw(eye);
}


void Enemy::setPatrolRange(float minX, float maxX) {
    this->minX = minX;
    this->maxX = maxX;
}


void Enemy::defeat() {
    alive = false;
}


bool Enemy::isAlive() const {
    return alive;
}
