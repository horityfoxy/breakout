#include "brick.h"

Brick::Brick(float x, float y, float width, float height, sf::Color color)
{
    m_shape.setSize({width, height});
    m_shape.setPosition({x, y});
    m_shape.setFillColor(color);
    m_shape.setOutlineThickness(1.f);
    m_shape.setOutlineColor(sf::Color(0, 0, 0, 80));
}

void Brick::draw(sf::RenderWindow& window) const
{
    if (!m_destroyed)
        window.draw(m_shape);
}

sf::FloatRect Brick::getBounds() const
{
    return m_shape.getGlobalBounds();
}

void Brick::destroy()
{
    m_destroyed = true;
}

bool Brick::isDestroyed() const
{
    return m_destroyed;
}
