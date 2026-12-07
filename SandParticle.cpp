#include "SandParticle.h"

#include <cstdlib>

SandParticle::SandParticle(float x, float y) : position(x, y), velocity(0, 0) {}

void SandParticle::update(const ChladniPlate& plate) {
    // Convert float position to grid index
    int gx = static_cast<int>(position.x);
    int gy = static_cast<int>(position.y);

    double amp = plate.getAmplitudeAt(gx, gy);

    // If vibration is high (antinode), move randomly to find a node [cite: 11]
    if (std::abs(amp) > 0.05) {
        velocity.x = (rand() % 3 - 1) * 2.0f;
        velocity.y = (rand() % 3 - 1) * 2.0f;
    } else {
        velocity *= 0.5f; // Friction: settle at the node [cite: 11]
    }

    position += velocity;
}