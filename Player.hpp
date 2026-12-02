#ifndef PLAYER_HPP
#define PLAYER_HPP
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <string>
#include "GameObject.hpp"
#include "Platform.hpp"
#include "Enemy.hpp"
#include "Coin.hpp"

using namespace sf;
using namespace std;


class Player : public GameObject {
    private:
        string name;
        int lives;
        int score;
        float velocityX;
        float velocityY;
        float moveSpeed;
        float jumpStrength;
        bool onGround;
        float spawnX;
        float spawnY;
        float invincibleTimer;
        SoundBuffer jumpBuffer;
        SoundBuffer damageBuffer;
        Sound jumpSound;
        Sound damageSound;

    public:
        Player(float x, float y);
        void handleInput();
        void update(float deltaTime) override;
        void draw(RenderWindow &window) override;
        void jump();
        void resolveCollision(const Platform& p);
//        void resolveEnemyCollision(Enemy& e);
        void bounce();
        void collectCoin(Coin& c);
        void takeDamage();
        bool isInvincible() const;
        void respawn();
        void setSpawn(float x, float y);
        bool isAlive() const;
        void resetRun();
        int getScore() const;
        int getLives() const;
        Player& operator+=(int points);
        void setName(const string& newName);
        string getName() const;
        string getScore() const;
};

#endif
