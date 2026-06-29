#include "game.h"
#include <algorithm>
#include <string>

Game::Game()
{
    m_window.create(
        sf::VideoMode({WIDTH, HEIGHT}),
        "Ping Pong",
        sf::Style::Default & ~sf::Style::Resize);

    sf::Image icon;
    if (icon.loadFromFile("assets/img/icon.png"))
        m_window.setIcon(icon);

    if (m_font.openFromFile("C:/Windows/Fonts/arial.ttf"))
    {
        m_livesText.emplace(m_font, "", 22u);
        m_livesText->setFillColor(sf::Color::White);
        m_livesText->setPosition({10.f, 10.f});

        m_scoreText.emplace(m_font, "", 22u);
        m_scoreText->setFillColor(sf::Color::White);

        m_gameOverText.emplace(m_font, "", 38u);
        m_gameOverText->setFillColor(sf::Color::White);
    }

    resetAll();
}

void Game::run()
{
    while (m_window.isOpen())
    {
        float dt = m_clock.restart().asSeconds();
        processEvents();
        update(dt);
        render();
    }
}

void Game::processEvents()
{
    while (const auto event = m_window.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
            m_window.close();

        if (m_state == GameState::GameOver)
            if (const auto* key = event->getIf<sf::Event::KeyPressed>())
                if (key->code == sf::Keyboard::Key::R)
                    resetAll();
    }
}

void Game::update(float deltaTime)
{
    if (m_state != GameState::Playing) return;

    m_board.update(deltaTime, m_window.getSize());
    m_ball.update(deltaTime, m_window.getSize());

    handleCollisions();

    if (m_ball.isOutOfBounds(m_window.getSize()))
    {
        --m_lives;
        updateHud();

        if (m_lives <= 0)
        {
            m_state = GameState::GameOver;
            if (m_gameOverText)
            {
                m_gameOverText->setString(
                    "GAME OVER\nScore: " + std::to_string(m_score) +
                    "\n\nPress R to restart");

                auto b = m_gameOverText->getLocalBounds();
                m_gameOverText->setOrigin({
                    b.position.x + b.size.x / 2.f,
                    b.position.y + b.size.y / 2.f});
                m_gameOverText->setPosition({WIDTH / 2.f, HEIGHT / 2.f});
            }
            return;
        }

        resetLevel();
    }

    if (m_level.isEmpty())
        resetLevel();
}

void Game::handleCollisions()
{
    // --- Мяч и доска ---
    if (m_ball.getBounds().findIntersection(m_board.getBounds()))
    {
        sf::FloatRect ballBounds  = m_ball.getBounds();
        sf::FloatRect boardBounds = m_board.getBounds();

        float ballCenterX  = ballBounds.position.x  + ballBounds.size.x  / 2.f;
        float boardCenterX = boardBounds.position.x + boardBounds.size.x / 2.f;
        float offset = (ballCenterX - boardCenterX) / (boardBounds.size.x / 2.f);

        m_ball.deflect(offset);
        m_ball.setPosition(ballBounds.position.x,
            boardBounds.position.y - ballBounds.size.y);
    }

    // --- Мяч и кирпичи ---
    for (auto& brick : m_level.getBricks())
    {
        if (brick.isDestroyed()) continue;

        sf::FloatRect ballBounds  = m_ball.getBounds();
        sf::FloatRect brickBounds = brick.getBounds();

        if (!ballBounds.findIntersection(brickBounds)) continue;

        float overlapLeft   = (ballBounds.position.x  + ballBounds.size.x)  - brickBounds.position.x;
        float overlapRight  = (brickBounds.position.x + brickBounds.size.x) - ballBounds.position.x;
        float overlapTop    = (ballBounds.position.y  + ballBounds.size.y)  - brickBounds.position.y;
        float overlapBottom = (brickBounds.position.y + brickBounds.size.y) - ballBounds.position.y;

        if (std::min(overlapLeft, overlapRight) < std::min(overlapTop, overlapBottom))
            m_ball.reflectX();
        else
            m_ball.reflectY();

        brick.destroy();
        m_score += SCORE_PER_BRICK;
        updateHud();
        break;
    }
}

void Game::render()
{
    m_window.clear(sf::Color(15, 15, 35));

    if (m_state == GameState::Playing)
    {
        m_level.draw(m_window);
        m_board.draw(m_window);
        m_ball.draw(m_window);
    }

    if (m_livesText)  m_window.draw(*m_livesText);
    if (m_scoreText)  m_window.draw(*m_scoreText);

    if (m_state == GameState::GameOver && m_gameOverText)
        m_window.draw(*m_gameOverText);

    m_window.display();
}

void Game::resetLevel()
{
    m_level = Level(WIDTH);
    m_ball.reset(WIDTH / 2.f, HEIGHT / 2.f);
    m_board.setPosition(
        (WIDTH - m_board.getSize().x) / 2.f,
        HEIGHT - m_board.getSize().y - 30.f);
}

void Game::resetAll()
{
    m_lives = START_LIVES;
    m_score = 0;
    m_state = GameState::Playing;
    resetLevel();
    updateHud();
}

void Game::updateHud()
{
    if (m_livesText)
        m_livesText->setString("Lives: " + std::to_string(m_lives));

    if (m_scoreText)
    {
        m_scoreText->setString("Score: " + std::to_string(m_score));
        auto b = m_scoreText->getLocalBounds();
        m_scoreText->setPosition({WIDTH - b.position.x - b.size.x - 10.f, 10.f});
    }
}
