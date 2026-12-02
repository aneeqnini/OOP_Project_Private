#ifndef LEVEL_HPP
#define LEVEL_HPP
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <memory>
#include "Player.hpp"
#include "Platform.hpp"
#include "Coin.hpp"
#include "Enemy.hpp"

using namespace sf;
using namespace std;


class Level {
    private:
        int levelNumber;
        string filePath;
        float levelWidth;
        float levelHeight;
        int requiredCoins;
        float spawnX;
        float spawnY;
        FloatRect exitBounds;
        vector<Platform> platforms;
        vector<Coin> coins;
        vector<unique_ptr<Enemy>> enemies;
        bool completed;

        void handlePlatformCollisions(Player& player);
        void handleCoinPickups(Player& player);
        void handleEnemyCollisions(Player& player);
        void checkExit(Player& player);
        void assignPatrolRanges();

    public:
        Level(int levelNumber);
        bool loadFromFile(const string& path);
        void update(Player& player, float deltaTime);
        void draw(RenderWindow& window);
        void reset();
        bool isExitUnlocked() const;
        int getCoinsCollected() const;
        int getRequiredCoins() const;
        bool isCompleted() const;
        float getSpawnX() const;
        float getSpawnY() const;
        float getWidth() const;
        float getHeight() const;
};

#endif
