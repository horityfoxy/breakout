#include "ball.h"
#include <cmath>
#include <algorithm>

Ball::Ball() {
    m_shape.setFillColor(sf::Color::White);
}

void Ball::update(float deltaTime, const sf::Vector2u& windowSize) {
    sf::Vector2f pos = m_shape.getPosition();
    pos += m_velocity * deltaTime;

    // Отражение от левой и правой стены
    if (pos.x < 0.f) {
        pos.x = 0.f;
        m_velocity.x *= -1.f;
    }
    if (pos.x + m_radius * 2.f > static_cast<float>(windowSize.x)) {
        pos.x = static_cast<float>(windowSize.x) - m_radius * 2.f;
        m_velocity.x *= -1.f;
    }

    // Отражение от верхней стены
    if (pos.y < 0.f) {
        pos.y = 0.f;
        m_velocity.y *= -1.f;
    }

    m_shape.setPosition(pos);
}

void Ball::setPosition(float x, float y) {
    m_shape.setPosition({x, y});
}

void Ball::reset(float x, float y) {
    m_shape.setPosition({x, y});
    m_velocity = {250.f, -350.f};
}

void Ball::reflectX() { m_velocity.x *= -1.f; }
void Ball::reflectY() { m_velocity.y *= -1.f; }

void Ball::deflect(float normalizedOffset) {
    // Сохраняем текущую скорость (модуль вектора)
    float speed = std::sqrt(m_velocity.x * m_velocity.x + m_velocity.y * m_velocity.y);

    // Горизонтальная составляющая зависит от места удара (-1..+1)
    m_velocity.x = std::clamp(normalizedOffset, -1.f, 1.f) * speed * 0.8f;

    // Вертикальная: всегда вверх, восстанавливаем оставшуюся скорость
    float remainingSpeed = std::sqrt(std::max(0.f, speed * speed - m_velocity.x * m_velocity.x));
    m_velocity.y = -remainingSpeed;
}

sf::FloatRect Ball::getBounds() const {
    return m_shape.getGlobalBounds();
}

void Ball::draw(sf::RenderWindow& window) const {
    window.draw(m_shape);
}

bool Ball::isOutOfBounds(const sf::Vector2u& windowSize) const {
    return m_shape.getPosition().y > static_cast<float>(windowSize.y);
}