#pragma once

#include <SFML/Graphics.hpp>

class Ball
{
public:
    Ball();
    void update(float deltaTime, const sf::Vector2u& windowSize);
    void draw(sf::RenderWindow& window) const;
    void setPosition(float x, float y);
    void reset(float x, float y);
    void deflect(float normalizedOffset);
    void reflectX();
    void reflectY();
    sf::FloatRect getBounds() const;
    bool isOutOfBounds(const sf::Vector2u& windowSize) const;

private:
    float m_radius = 10.0f;
    sf::Vector2f m_velocity{250.f, -350.f};
    sf::CircleShape m_shape{m_radius};
};

