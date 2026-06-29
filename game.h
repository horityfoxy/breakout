#pragma once

#include <SFML/Graphics.hpp>
#include <optional>
#include "board.h"
#include "ball.h"
#include "level.h"

enum class GameState { Playing, GameOver };

class Game
{
public:
    Game();
    void run();

private:
    static constexpr unsigned WIDTH       = 600;
    static constexpr unsigned HEIGHT      = 1000;
    static constexpr int      START_LIVES = 3;
    static constexpr int      SCORE_PER_BRICK = 10;

    void processEvents();
    void update(float deltaTime);
    void render();
    void handleCollisions();
    void resetLevel();
    void resetAll();
    void updateHud();

    sf::RenderWindow m_window;
    sf::Clock        m_clock;

    Board m_board;
    Ball  m_ball;
    Level m_level{WIDTH};

    GameState m_state = GameState::Playing;
    int m_lives = START_LIVES;
    int m_score = 0;

    sf::Font                 m_font;
    std::optional<sf::Text>  m_livesText;
    std::optional<sf::Text>  m_scoreText;
    std::optional<sf::Text>  m_gameOverText;
};
