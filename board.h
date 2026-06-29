#pragma once

#include <SFML/Graphics.hpp>

class Board
{
public:
    Board();
    void draw(sf::RenderWindow& window) const;
    void setPosition(float x, float y);
    void update(float deltaTime, const sf::Vector2u& windowSize);
    sf::Vector2f getSize() const;
    sf::FloatRect getBounds() const;
private:
    float m_width = 120.0f;
    float m_height = 20.0f;
    float m_speed = 500.0f;
    sf::RectangleShape m_shape;
};