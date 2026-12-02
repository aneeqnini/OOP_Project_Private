#include "Player.hpp"
#include <algorithm>
#include <optional>
#include <iostream>

using namespace sf;
using namespace std;

namespace {
    const float GRAVITY = 1400.f;
    const float MAX_FALL_SPEED = 900.f;
    const int   START_LIVES = 3;
    const float INVINCIBLE_TIME = 2.f;
}


Player::Player(float x, float y)
    : GameObject(x, y, 32.f, 48.f),
      name("Player"),
      lives(START_LIVES),
      score(0),
      velocityX(0.f),
      velocityY(0.f),
      moveSpeed(200.f),
      jumpStrength(620.f),
      onGround(false),
      spawnX(x),
      spawnY(y),
      invincibleTimer(0.f),
      jumpSound(jumpBuffer),
      damageSound(damageBuffer) {
    if (!jumpBuffer.loadFromFile("assets/sounds/jump.mp3"))
        cout << "Could not load jump sound" << endl;
    if (!damageBuffer.loadFromFile("assets/sounds/damage.mp3"))
        cout << "Could not load damage sound" << endl;
}


void Player::handleInput() {
    velocityX = 0.f;

    if (Keyboard::isKeyPressed(Keyboard::Key::Left) || Keyboard::isKeyPressed(Keyboard::Key::A))
        velocityX -= moveSpeed;
    if (Keyboard::isKeyPressed(Keyboard::Key::Right) || Keyboard::isKeyPressed(Keyboard::Key::D))
        velocityX += moveSpeed;

    if (Keyboard::isKeyPressed(Keyboard::Key::Space) ||
        Keyboard::isKeyPressed(Keyboard::Key::Up) ||
        Keyboard::isKeyPressed(Keyboard::Key::W))
        jump();
}


void Player::update(float deltaTime) {
    if (invincibleTimer > 0.f)
        invincibleTimer -= deltaTime;

    velocityY += GRAVITY * deltaTime;
    velocityY = min(velocityY, MAX_FALL_SPEED);

    x += velocityX * deltaTime;
    y += velocityY * deltaTime;

    if (x < 0.f) x = 0.f;

    onGround = false;
}


void Player::draw(RenderWindow &window) {
    if (isInvincible() && (int)(invincibleTimer * 10) % 2 == 0)
        return;

    RectangleShape body({width, height});
    body.setPosition({x, y});
    body.setFillColor(Color(210, 54, 31));
    body.setOutlineColor(Color(60, 60, 60));
    body.setOutlineThickness(-2.f);
    window.draw(body);
}


void Player::jump() {
    if (onGround) {
        velocityY = -jumpStrength;
        onGround = false;
        jumpSound.play();
    }
}


void Player::resolveCollision(const Platform& p) {
    FloatRect pb = p.getBounds();
    optional<FloatRect> overlap = getBounds().findIntersection(pb);
    if (!overlap)
        return;

    if (overlap->size.y < overlap->size.x) {
        if (y < pb.position.y) {
            y -= overlap->size.y;
            onGround = true;
        } else {
            y += overlap->size.y;
        }
        velocityY = 0.f;
    } else {
        if (x < pb.position.x)
            x -= overlap->size.x;
        else
            x += overlap->size.x;
    }
}


void Player::bounce() {
    velocityY = -jumpStrength * 0.6f;
    onGround = false;
}


void Player::takeDamage() {
    lives--;
    damageSound.play();
    respawn();
    invincibleTimer = INVINCIBLE_TIME;
}


bool Player::isInvincible() const {
    return invincibleTimer > 0.f;
}


void Player::respawn() {
    x = spawnX;
    y = spawnY;
    velocityX = 0.f;
    velocityY = 0.f;
    onGround = false;
}


void Player::setSpawn(float x, float y) {
    spawnX = x;
    spawnY = y;
}

bool Player::isAlive() const {
    return lives > 0;
}


void Player::resetRun() {
    lives = START_LIVES;
    score = 0;
    invincibleTimer = 0.f;
    respawn();
}


int Player::getScore() const {
    return score;
}


int Player::getLives() const {
    return lives;
}


Player& Player::operator+=(int points) {
    score += points;
    return *this;
}

void Player::collectCoin(Coin& c) {
    if (!c.isCollected()) {
        *this += c.collect();
    }
}

void Player::setName(const string& newName) {
    if (newName.empty()) {
        name = "Player";
    } else {
        name = newName;
    }
}

string Player::getName() const {
    return name;
}
