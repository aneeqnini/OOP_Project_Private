#include "Platform.hpp"

using namespace sf;


Platform::Platform(float x, float y, float w, float h)
    : GameObject(x, y, w, h) {}


void Platform::update(float deltaTime) {
    (void)deltaTime;
}


void Platform::draw(RenderWindow &window) {
    RectangleShape body({width, height});
    body.setPosition({x, y});
    body.setFillColor(Color(21, 20, 47));
    body.setOutlineColor(Color(89, 238, 235));
    body.setOutlineThickness(-2.f);
    window.draw(body);

    float grassHeight = height < 10.f ? height : 10.f;
    RectangleShape grass({width, grassHeight});
    grass.setPosition({x, y});
    grass.setFillColor(Color(89, 238, 235));
    window.draw(grass);
}
