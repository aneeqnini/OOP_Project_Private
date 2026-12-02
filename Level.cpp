#include "Level.hpp"
#include "EnemyFactory.hpp"
#include "AssetManager.hpp"
#include <fstream>
#include <iostream>

using namespace sf;
using namespace std;

const float TILE = 32.f;


Level::Level(int levelNumber)
    : levelNumber(levelNumber),
      filePath(""),
      levelWidth(960.f),
      levelHeight(540.f),
      requiredCoins(0),
      spawnX(64.f),
      spawnY(400.f),
      exitBounds({0.f, 0.f}, {0.f, 0.f}),
      completed(false) {}


// # = platform, C = coin, P = patroller, F = flyer, S = start, E = exit door
bool Level::loadFromFile(const string& path) {
    filePath = path;
    platforms.clear();
    coins.clear();
    enemies.clear();
    completed = false;

    ifstream file(path);
    if (!file.is_open()) {
        cout << "Could not open level file: " << path << endl;
        return false;
    }

    string line;
    int row = 0;
    int longestRow = 0;

    while (getline(file, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        int col = 0;
        while (col < (int)line.size()) {
            char letter = line[col];
            float x = col * TILE;
            float y = row * TILE;

            if (letter == '#') {
                // joins # that are next to each other into one long platform
                int start = col;
                while (col < (int)line.size() && line[col] == '#') {
                    col++;
                }
                int length = col - start;
                platforms.push_back(Platform(start * TILE, y, length * TILE, TILE));
                continue;
            }
            else if (letter == 'C') {
                coins.push_back(Coin(x + 2.f, y + 2.f, 10));
            }
            else if (letter == 'P' || letter == 'F') {
                enemies.push_back(EnemyFactory::create(letter, x, y));
            }
            else if (letter == 'S') {
                spawnX = x;
                spawnY = y - 16.f;
            }
            else if (letter == 'E') {
                exitBounds = FloatRect({x, y - TILE}, {TILE, TILE * 2.f});
            }

            col++;
        }

        if ((int)line.size() > longestRow) {
            longestRow = line.size();
        }
        row++;
    }

    levelWidth = longestRow * TILE;
    levelHeight = row * TILE;
    requiredCoins = coins.size();

    assignPatrolRanges();
    return true;
}


// makes each enemy walk only on the platform it is standing on
void Level::assignPatrolRanges() {
    for (int i = 0; i < (int)enemies.size(); i++) {
        FloatRect e = enemies[i]->getBounds();
        float enemyBottom = e.position.y + e.size.y;
        float enemyMiddle = e.position.x + e.size.x / 2.f;

        for (int j = 0; j < (int)platforms.size(); j++) {
            FloatRect p = platforms[j].getBounds();
            float platformLeft = p.position.x;
            float platformRight = p.position.x + p.size.x;
            float platformTop = p.position.y;

            bool standingOnIt = (enemyBottom == platformTop);
            bool aboveIt = (enemyMiddle >= platformLeft && enemyMiddle <= platformRight);

            if (standingOnIt && aboveIt) {
                enemies[i]->setPatrolRange(platformLeft, platformRight);
            }
        }
    }
}


void Level::update(Player& player, float deltaTime) {
    for (int i = 0; i < (int)enemies.size(); i++) {
        enemies[i]->update(deltaTime);
    }

    handlePlatformCollisions(player);
    handleCoinPickups(player);
    handleEnemyCollisions(player);
    checkExit(player);
}


void Level::handlePlatformCollisions(Player& player) {
    for (int i = 0; i < (int)platforms.size(); i++) {
        player.resolveCollision(platforms[i]);
    }
}


void Level::handleCoinPickups(Player& player) {
    for (int i = 0; i < (int)coins.size(); i++) {
        if (coins[i].isCollected() == false && player.intersects(coins[i])) {
            player.collectCoin(coins[i]);
            AssetManager::getInstance().playSound("coin");
        }
    }
}


void Level::handleEnemyCollisions(Player& player) {
    for (int i = 0; i < (int)enemies.size(); i++) {
        Enemy& enemy = *enemies[i];

        if (enemy.isAlive() == false) {
            continue;
        }
        if (player.intersects(enemy) == false) {
            continue;
        }

        FloatRect p = player.getBounds();
        float playerBottom = p.position.y + p.size.y;
        float enemyTop = enemy.getBounds().position.y;

        // feet near the enemy's head = stomp, otherwise the player gets hurt
        if (playerBottom - enemyTop < 16.f) {
            enemy.defeat();
            player.bounce();
            player += 50;
            AssetManager::getInstance().playSound("stomp");
        }
        else if (player.isInvincible() == false) {
            player.takeDamage();
        }
    }
}


void Level::checkExit(Player& player) {
    if (isExitUnlocked() && player.intersects(exitBounds)) {
        completed = true;
    }
}


void Level::draw(RenderWindow& window) {
    for (int i = 0; i < (int)platforms.size(); i++) {
        platforms[i].draw(window);
    }

    // grey door = locked, cyan door = open
    RectangleShape door(exitBounds.size);
    door.setPosition(exitBounds.position);
    if (isExitUnlocked()) {
        door.setFillColor(Color(89, 238, 235));
    } else {
        door.setFillColor(Color(110, 110, 110));
    }
    door.setOutlineColor(Color(30, 30, 30));
    door.setOutlineThickness(-3.f);
    window.draw(door);

    for (int i = 0; i < (int)coins.size(); i++) {
        coins[i].draw(window);
    }

    for (int i = 0; i < (int)enemies.size(); i++) {
        enemies[i]->draw(window);
    }
}


void Level::reset() {
    loadFromFile(filePath);
}


bool Level::isExitUnlocked() const {
    return getCoinsCollected() >= requiredCoins;
}


int Level::getCoinsCollected() const {
    int count = 0;
    for (int i = 0; i < (int)coins.size(); i++) {
        if (coins[i].isCollected()) {
            count++;
        }
    }
    return count;
}


int Level::getRequiredCoins() const {
    return requiredCoins;
}

bool Level::isCompleted() const {
    return completed;
}

float Level::getSpawnX() const {
    return spawnX;
}

float Level::getSpawnY() const {
    return spawnY;
}

float Level::getWidth() const {
    return levelWidth;
}

float Level::getHeight() const {
    return levelHeight;
}
