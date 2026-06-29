#pragma once

#include <SFML/Graphics.hpp>

class Brick
{
public:
    Brick(float x, float y, float width, float height, sf::Color color);
    void draw(sf::RenderWindow& window) const;
    sf::FloatRect getBounds() const;
    void destroy();
    bool isDestroyed() const;

private:
    sf::RectangleShape m_shape;
    bool m_destroyed = false;
};
