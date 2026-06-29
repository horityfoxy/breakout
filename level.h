#pragma once

#include "brick.h"
#include <vector>

class Level
{
public:
    explicit Level(unsigned windowWidth);
    void draw(sf::RenderWindow& window) const;
    std::vector<Brick>& getBricks();
    bool isEmpty() const;

private:
    std::vector<Brick> m_bricks;
};
