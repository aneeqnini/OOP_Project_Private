#ifndef GAME_HPP
#define GAME_HPP
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <string>
#include <memory>
#include "Player.hpp"
#include "GameState.hpp"
#include "Level.hpp"
#include "ScoreBoard.hpp"

using namespace sf;


class Game {
    private:
        RenderWindow window;
        Player player;
        unique_ptr<Level> level;
        int currentLevel;
        View camera;
        ScoreBoard scoreBoard;
        bool scoreSaved;
        GameState state;
        Font font;
        Texture energyTexture;
        SoundBuffer musicBuffer;
        Sound music;
        void processEvents();
        void handleKey(Keyboard::Key key);
        void startGame();
        void loadLevel(int number);
        void saveScore();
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
