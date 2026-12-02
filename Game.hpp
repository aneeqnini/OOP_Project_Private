#ifndef GAME_HPP
#define GAME_HPP
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <string>
#include "Player.hpp"
#include "Platform.hpp"
#include "GameState.hpp"

using namespace sf;


class Game {
    private:
        RenderWindow window;
        Player player;
        Platform platform;
        GameState state;
        Font font;
        Texture energyTexture;
        SoundBuffer musicBuffer;
        Sound music;
        void processEvents();
        void handleKey(Keyboard::Key key);
        void startGame();
        void update(float deltaTime);
        void render();
        void drawText(const std::string& str, float y, unsigned int size, Color color, float x = 480.f);
        void drawHeart(float x, float y, Color color);
        void drawHUD();
        void drawMenu();
        void drawPause();
        void drawGameOver();
        void drawVictory();
        void drawHighScores();

    public:
        Game();
        void run();
};

#endif
