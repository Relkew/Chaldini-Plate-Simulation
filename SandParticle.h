#ifndef SANDPARTICLE_HPP
#define SANDPARTICLE_HPP

#include <SFML/Graphics.hpp>
#include "ChladniPlate.h"

class SandParticle {
public:
    sf::Vector2f position;
    sf::Vector2f velocity;

    SandParticle(float x, float y);
    void update(const ChladniPlate& plate);
};

#endif