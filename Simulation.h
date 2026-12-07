#ifndef FINAL_PROJECT_SIMULATION_H
#define FINAL_PROJECT_SIMULATION_H

#include <SFML/Graphics.hpp>
#include "ChladniPlate.h"
#include "SandParticle.h"
#include <vector>
#include <string>

class Simulation {
private:
    sf::RenderWindow window;
    ChladniPlate plate;
    std::vector<SandParticle> sand;
    float currentFreq;

    // Slider variables
    sf::RectangleShape sliderTrack;
    sf::RectangleShape sliderHandle;
    bool isDragging;
    float minFreq;
    float maxFreq;

    sf::Font font;
    sf::Text freqText;

    // Input Variables
    bool isTyping;
    std::string inputBuffer;

    // Helper functions
    void setFrequency(float freq);
    void updateUIText();

    // Timer setup
    sf::Clock simulationTimer;
    sf::Text timerText;

    // CSV Setup
    void logDataToCSV();
    std::string getShapeName(PlateShape shape);

    // GIF frame recording (toggle with G)
    bool recording = false;
    int frameCount = 0;
    sf::Texture captureTexture;

public:
    Simulation();
    void run();
};

#endif //FINAL_PROJECT_SIMULATION_H