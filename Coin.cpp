#include "Coin.hpp"

using namespace sf;

//coin constructor
Coin::Coin(float x, float y, int value)
    : GameObject(x, y, 28.f, 28.f), value(value), collected(false) {}

void Coin::update(float deltaTime) {
    (void)deltaTime;
}

void Coin::draw(RenderWindow &window) {
    if (collected) //dont draw collected coins
        return; 

    static Texture coinTexture; //texture shared by all coins, loaded once
    static bool triedLoading = false;
    static bool textureLoaded = false;

    if (!triedLoading) {
        triedLoading = true;
        textureLoaded = coinTexture.loadFromFile("assets/sprites/coin.png");
    }

    if (textureLoaded) {
        Sprite sprite(coinTexture);
        sprite.setPosition({x, y});
        Vector2u texSize = coinTexture.getSize();
        sprite.setScale({width / static_cast<float>(texSize.x),
                         height / static_cast<float>(texSize.y)}); //downscale to fit hitbox
        window.draw(sprite);
        return;
    }
    else{ // if the texture failed to load, draw a circle as a fallback
        CircleShape coinShape(width / 2.f);
        coinShape.setPosition({x, y});
        coinShape.setFillColor(Color(255, 215, 0));
        coinShape.setOutlineColor(Color(218, 165, 32));
        coinShape.setOutlineThickness(-2.f);
        window.draw(coinShape);
    }
}

int Coin::collect() {
    if (collected)
        return 0;

    collected = true;
    return value;
}

bool Coin::isCollected() const {
    return collected;
}
