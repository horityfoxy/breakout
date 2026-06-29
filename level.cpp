#include "level.h"

namespace
{
    constexpr int   COLS         = 8;
    constexpr int   ROWS         = 5;
    constexpr float PADDING      = 4.f;
    constexpr float BRICK_HEIGHT = 25.f;
    constexpr float START_Y      = 80.f;

    // Color of row 
    const sf::Color ROW_COLORS[ROWS] = {
        sf::Color(255, 255, 255), 
        sf::Color(255, 255, 255), 
        sf::Color(255, 255, 255), 
        sf::Color(255, 255, 255), 
        sf::Color(255, 255, 255),
    };
}

Level::Level(unsigned windowWidth)
{
    float totalPadding = PADDING * (COLS + 1);
    float brickWidth   = (static_cast<float>(windowWidth) - totalPadding) / COLS;

    for (int row = 0; row < ROWS; ++row)
    {
        for (int col = 0; col < COLS; ++col)
        {
            float x = PADDING + col * (brickWidth + PADDING);
            float y = START_Y + row * (BRICK_HEIGHT + PADDING);
            m_bricks.emplace_back(x, y, brickWidth, BRICK_HEIGHT, ROW_COLORS[row]);
        }
    }
}

void Level::draw(sf::RenderWindow& window) const
{
    for (const auto& brick : m_bricks)
        brick.draw(window);
}

std::vector<Brick>& Level::getBricks()
{
    return m_bricks;
}

bool Level::isEmpty() const
{
    for (const auto& brick : m_bricks)
        if (!brick.isDestroyed())
            return false;
    return true;
}
