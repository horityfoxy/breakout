#include "board.h"

Board::Board(){
    m_shape.setSize({ m_width, m_height });
    m_shape.setFillColor(sf::Color::White);
}

void Board::draw(sf::RenderWindow& window) const{
    window.draw(m_shape);
}

void Board::setPosition(float x, float y) {
    m_shape.setPosition({ x, y });
}

void Board::update(float deltaTime, const sf::Vector2u& windowSize) {
    float direction = 0.f;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
        direction -= 1.f;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
        direction += 1.f;

    float x = m_shape.getPosition().x;
    x += direction * m_speed * deltaTime;

    if (x < 0.f)
        x = 0.f;

    if (x > windowSize.x - m_width)
        x = windowSize.x - m_width;

    m_shape.setPosition({ x, m_shape.getPosition().y });
}

sf::Vector2f Board::getSize() const {
    return m_shape.getSize();
}

sf::FloatRect Board::getBounds() const {
    return m_shape.getGlobalBounds();
}