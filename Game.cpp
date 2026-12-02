#include "Game.hpp"
#include <optional>
#include <iostream>
#include "AssetManager.hpp"

using namespace sf;
using namespace std;


Game::Game()
    : window(VideoMode({960, 540}), "Energy Dash"),
      player(450.f, 200.f),
      currentLevel(1),
      camera(FloatRect({0.f, 0.f}, {960.f, 540.f})),
      scoreBoard("highscores.csv", 10),
      scoreSaved(false),
      state(GameState::MENU),
      music(musicBuffer) {
    window.setFramerateLimit(60);

    if (!font.openFromFile("assets/fonts/PressStart2P-Regular.ttf"))
        cout << "Could not load font" << endl;

    if (!energyTexture.loadFromFile("assets/sprites/coin.png"))
        cout << "Could not load energy icon" << endl;
    energyTexture.setSmooth(true);

    if (!musicBuffer.loadFromFile("assets/music/bg.mp3"))
        cout << "Could not load music" << endl;
    music.setLooping(true);
    music.play();
}


void Game::run() {
    Clock clock;
    while (window.isOpen()) {
        float deltaTime = clock.restart().asSeconds();
        processEvents();
        update(deltaTime);
        render();
    }
}


void Game::processEvents() {
    while (const optional<Event> event = window.pollEvent()) {
        if (event->is<Event::Closed>())
            window.close();
        else if (const Event::KeyPressed* key = event->getIf<Event::KeyPressed>())
            handleKey(key->code);
    }
}


void Game::handleKey(Keyboard::Key key) {
    if (state == GameState::MENU) {
        if (key == Keyboard::Key::Enter)
            startGame();
        else if (key == Keyboard::Key::H)
            state = GameState::HIGH_SCORES;
        else if (key == Keyboard::Key::Escape)
            window.close();
    }
    else if (state == GameState::PLAYING) {
        if (key == Keyboard::Key::Escape)
            state = GameState::PAUSED;
    }
    else if (state == GameState::PAUSED) {
        if (key == Keyboard::Key::Escape)
            state = GameState::PLAYING;
        else if (key == Keyboard::Key::R)
            startGame();
        else if (key == Keyboard::Key::M)
            state = GameState::MENU;
    }
    else if (state == GameState::GAME_OVER) {
        if (key == Keyboard::Key::R)
            startGame();
        else if (key == Keyboard::Key::Enter)
            state = GameState::MENU;
    }
    else {
        if (key == Keyboard::Key::Enter)
            state = GameState::MENU;
    }
}


void Game::startGame() {
    player.resetRun();
    scoreSaved = false;
    loadLevel(1);
    state = GameState::PLAYING;
}


void Game::loadLevel(int number) {
    currentLevel = number;
    level = make_unique<Level>(number);
    level->loadFromFile("levels/level" + to_string(number) + ".txt");

    player.setSpawn(level->getSpawnX(), level->getSpawnY());
    player.respawn();
}


void Game::saveScore() {
    if (scoreSaved == false) {
        scoreBoard.addScore(player.getName(), player.getScore());
        scoreSaved = true;
    }
}


void Game::update(float deltaTime) {
    if (state == GameState::PLAYING)
        music.setVolume(100.f);
    else
        music.setVolume(40.f);

    if (state != GameState::PLAYING)
        return;

    player.handleInput();
    player.update(deltaTime);
    level->update(player, deltaTime);

    if (player.getBounds().position.y > level->getHeight() + 100.f)
        player.takeDamage();

    if (level->isCompleted()) {
        AssetManager::getInstance().playSound("level_complete");
        if (currentLevel < 3) {
            loadLevel(currentLevel + 1);
        } else {
            state = GameState::VICTORY;
            saveScore();
        }
    }

    if (!player.isAlive()) {
        state = GameState::GAME_OVER;
        saveScore();
    }
}


void Game::render() {
    window.clear(Color(38, 23, 68));

    if ((state == GameState::PLAYING || state == GameState::PAUSED) && level) {
        // camera follows the player but stops at the ends of the level
        float cameraX = player.getBounds().position.x + 16.f;
        if (cameraX > level->getWidth() - 480.f)
            cameraX = level->getWidth() - 480.f;
        if (cameraX < 480.f)
            cameraX = 480.f;
        camera.setCenter({cameraX, 270.f});

        window.setView(camera);
        level->draw(window);
        player.draw(window);

        window.setView(window.getDefaultView());
        drawHUD();
    }

    if (state == GameState::MENU)
        drawMenu();
    else if (state == GameState::PAUSED)
        drawPause();
    else if (state == GameState::GAME_OVER)
        drawGameOver();
    else if (state == GameState::VICTORY)
        drawVictory();
    else if (state == GameState::HIGH_SCORES)
        drawHighScores();

    window.display();
}


void Game::drawText(const string& str, float y, unsigned int size, Color color, float x) {
    Text text(font, str, size);
    text.setFillColor(color);

    FloatRect bounds = text.getLocalBounds();
    text.setOrigin({bounds.position.x + bounds.size.x / 2.f, 0.f});
    text.setPosition({x, y});

    window.draw(text);
}


void Game::drawMenu() {
    drawText("ENERGY DASH", 120.f, 48, Color(89, 238, 235));
    drawText("ENTER - Play", 270.f, 24, Color::White);
    drawText("H - High Scores", 320.f, 24, Color::White);
    drawText("ESC - Quit", 370.f, 24, Color::White);
}


void Game::drawPause() {
    RectangleShape shade({960.f, 540.f});
    shade.setFillColor(Color(0, 0, 0, 150));
    window.draw(shade);

    drawText("PAUSED", 90.f, 48, Color(89, 238, 235));
    drawText("ESC - Resume", 200.f, 24, Color::White);
    drawText("R - Restart", 250.f, 24, Color::White);
    drawText("M - Main Menu", 300.f, 24, Color::White);
}


void Game::drawGameOver() {
    drawText("GAME OVER", 140.f, 48, Color(255, 42, 37));
    drawText("Score: " + to_string(player.getScore()), 250.f, 24, Color::White);
    drawText("R - Retry", 330.f, 24, Color::White);
    drawText("ENTER - Main Menu", 380.f, 24, Color::White);
}


void Game::drawVictory() {
    drawText("YOU WIN!", 140.f, 48, Color(2, 174, 100));
    drawText("Score: " + to_string(player.getScore()), 250.f, 24, Color::White);
    drawText("ENTER - Main Menu", 350.f, 24, Color::White);
}


void Game::drawHighScores() {
    drawText("HIGH SCORES", 60.f, 48, Color(89, 238, 235));

    const vector<ScoreRecord>& records = scoreBoard.getRecords();
    if (records.empty())
        drawText("No scores yet", 240.f, 20, Color::White);

    for (int i = 0; i < (int)records.size() && i < 5; i++) {
        string line = to_string(i + 1) + ". " + records[i].getPlayerName()
                    + "  " + to_string(records[i].getScore());
        drawText(line, 160.f + i * 45.f, 20, Color::White);
    }

    drawText("ENTER - Back", 440.f, 24, Color::White);
}


void Game::drawHeart(float x, float y, Color color) {
    const int HEART[6][7] = {
        {0, 1, 1, 0, 1, 1, 0},
        {1, 1, 1, 1, 1, 1, 1},
        {1, 1, 1, 1, 1, 1, 1},
        {0, 1, 1, 1, 1, 1, 0},
        {0, 0, 1, 1, 1, 0, 0},
        {0, 0, 0, 1, 0, 0, 0}
    };
    const float PIXEL = 4.f;

    RectangleShape pixel({PIXEL, PIXEL});
    pixel.setFillColor(color);

    for (int row = 0; row < 6; row++) {
        for (int col = 0; col < 7; col++) {
            if (HEART[row][col] == 1) {
                pixel.setPosition({x + col * PIXEL, y + row * PIXEL});
                window.draw(pixel);
            }
        }
    }
}


void Game::drawHUD() {
    for (int i = 0; i < 3; i++) {
        if (i < player.getLives())
            drawHeart(30.f + i * 36.f, 22.f, Color(255, 42, 37));
        else
            drawHeart(30.f + i * 36.f, 22.f, Color(90, 25, 45));
    }

    drawText("Score: " + to_string(player.getScore()), 26.f, 16, Color::White);
    Sprite icon(energyTexture);
    icon.setScale({28.f / 174.f, 28.f / 174.f});
    icon.setPosition({736.f, 20.f});
    window.draw(icon);

    drawText("Energy: " + to_string(level->getCoinsCollected()) + "/"
             + to_string(level->getRequiredCoins()), 26.f, 16, Color::White, 860.f);
    drawText("Level " + to_string(currentLevel), 56.f, 12, Color(89, 238, 235));
}
