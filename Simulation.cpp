#include "Simulation.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <cmath>
#include <fstream> // Included for CSV logging
#include <filesystem> // Included for frame recording

Simulation::Simulation() :
    window(sf::VideoMode(700, 800), "Chladni Plate Simulation"), // Height expanded to 800 for UI space
    plate(700, 1.0),
    currentFreq(1.0f),
    isTyping(false),
    inputBuffer("") {

    minFreq = 1.0f;
    maxFreq = 2500.0f;
    isDragging = false;

    sliderTrack.setSize(sf::Vector2f(200.f, 10.f));
    sliderTrack.setPosition(20.f, 730.f); // Moved down into UI space
    sliderTrack.setFillColor(sf::Color(100, 100, 100));

    sliderHandle.setSize(sf::Vector2f(10.f, 30.f));
    sliderHandle.setFillColor(sf::Color::White);

    if (!font.loadFromFile("/Library/Fonts/Arial Unicode.ttf")) {
        std::cerr << "Failed to load font" << std::endl;
    }

    freqText.setFont(font);
    freqText.setCharacterSize(16);
    freqText.setFillColor(sf::Color::Yellow);
    freqText.setPosition(20.f, 760.f); // Moved down

    // Timer text setup
    timerText.setFont(font);
    timerText.setCharacterSize(16);
    timerText.setFillColor(sf::Color::Cyan);
    timerText.setPosition(400.f, 760.f); // Positioned to the right of the freq text

    // Initialize the UI and slider position
    setFrequency(currentFreq);

    // Sand Particles
    for (int i = 0; i < 50000; ++i) {
        sand.emplace_back(rand() % 700, rand() % 700);
    }
}

// Helper to convert Enum to String
std::string Simulation::getShapeName(PlateShape shape) {
    switch (shape) {
        case PlateShape::SQUARE: return "Square";
        case PlateShape::CIRCLE: return "Circle";
        case PlateShape::TRIANGLE: return "Triangle";
        case PlateShape::PENTAGON: return "Pentagon";
        case PlateShape::HEXAGON: return "Hexagon";
        case PlateShape::CUSTOM_MASK: return "Custom";
        default: return "Unknown";
    }
}

// Appends current time, freq, and shape to a CSV file
void Simulation::logDataToCSV() {
    std::ofstream file("simulation_log.csv", std::ios::app);

    if (file.is_open()) {
        file.seekp(0, std::ios::end);
        if (file.tellp() == 0) {
            file << "TimeElapsed(s),Frequency(Hz),Shape\n";
        }

        float timeInSeconds = simulationTimer.getElapsedTime().asSeconds();
        std::string shapeName = getShapeName(plate.getShape());

        file << std::fixed << std::setprecision(2) << timeInSeconds << ","
             << currentFreq << ","
             << shapeName << "\n";

        file.close();
        std::cout << "Data logged to simulation_log.csv!" << std::endl;
    } else {
        std::cerr << "Unable to open CSV file for writing." << std::endl;
    }
}

// Helper to keep slider, frequency, and text perfectly in sync
void Simulation::setFrequency(float freq) {
    // Clamp the frequency within bounds
    currentFreq = freq;
    if (currentFreq < minFreq) currentFreq = minFreq;
    if (currentFreq > maxFreq) currentFreq = maxFreq;

    // Move the visual handle to match the frequency
    float trackLeft = sliderTrack.getPosition().x;
    float trackWidth = sliderTrack.getSize().x;
    float percentage = (currentFreq - minFreq) / (maxFreq - minFreq);
    sliderHandle.setPosition(trackLeft + (percentage * trackWidth) - (sliderHandle.getSize().x / 2.0f), 720.f); // Shifted down

    updateUIText();

    // Reset timer when frequency changes
    simulationTimer.restart();
}

// Helper to update the text display based on current state
void Simulation::updateUIText() {
    if (isTyping) {
        freqText.setString("Enter Freq: " + inputBuffer + "_ (Press Enter to confirm)");
    } else {
        std::stringstream stream;
        stream << std::fixed << std::setprecision(0) << currentFreq;
        freqText.setString("Freq: " + stream.str() + " Hz | Shape: " + getShapeName(plate.getShape()) + " | [Enter] to type");
    }
}

void Simulation::run() {
    sf::VertexArray points(sf::Points, sand.size());

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) window.close();

            // --- Text Entry Logic ---
            if (event.type == sf::Event::TextEntered && isTyping) {
                // Only accept numbers and a decimal point
                if ((event.text.unicode >= '0' && event.text.unicode <= '9') || event.text.unicode == '.') {
                    inputBuffer += static_cast<char>(event.text.unicode);
                    updateUIText();
                }
            }

            // --- Key Press Logic ---
            if (event.type == sf::Event::KeyPressed) {
                if (isTyping) {
                    if (event.key.code == sf::Keyboard::Enter) {
                        // Confirm typing
                        isTyping = false;
                        if (!inputBuffer.empty()) {
                            try {
                                setFrequency(std::stof(inputBuffer));
                            } catch (...) { /* Ignore invalid float conversions */ }
                            inputBuffer = "";
                        }
                        updateUIText();
                    } else if (event.key.code == sf::Keyboard::Backspace) {
                        if (!inputBuffer.empty()) {
                            inputBuffer.pop_back();
                            updateUIText();
                        }
                    } else if (event.key.code == sf::Keyboard::Escape) {
                        // Cancel typing
                        isTyping = false;
                        inputBuffer = "";
                        updateUIText();
                    }
                } else {
                    // Not typing - handle standard shortcuts
                    if (event.key.code == sf::Keyboard::Enter) {
                        isTyping = true;
                        inputBuffer = "";
                        updateUIText();
                    }
                    // Fine tuning with arrows
                    else if (event.key.code == sf::Keyboard::Up) {
                        setFrequency(currentFreq + 1.0f);
                    }
                    else if (event.key.code == sf::Keyboard::Down) {
                        setFrequency(currentFreq - 1.0f);
                    }
                    // Fast tuning with right/left arrows
                    else if (event.key.code == sf::Keyboard::Right) {
                        setFrequency(currentFreq + 10.0f);
                    }
                    else if (event.key.code == sf::Keyboard::Left) {
                        setFrequency(currentFreq - 10.0f);
                    }
                    // --- DATA LOGGING KEY ---
                    else if (event.key.code == sf::Keyboard::L) {
                        logDataToCSV();
                    }
                    // --- SHAPE TOGGLES ---
                    else if (event.key.code == sf::Keyboard::S) {
                        plate.setShape(PlateShape::SQUARE);
                        updateUIText();
                        simulationTimer.restart();
                    }
                    else if (event.key.code == sf::Keyboard::C) {
                        plate.setShape(PlateShape::CIRCLE);
                        updateUIText();
                        simulationTimer.restart();
                    }
                    else if (event.key.code == sf::Keyboard::T) {
                        plate.setShape(PlateShape::TRIANGLE);
                        updateUIText();
                        simulationTimer.restart();
                    }
                    else if (event.key.code == sf::Keyboard::P) {
                        plate.setShape(PlateShape::PENTAGON);
                        updateUIText();
                        simulationTimer.restart();
                    }
                    else if (event.key.code == sf::Keyboard::H) {
                        plate.setShape(PlateShape::HEXAGON);
                        updateUIText();
                        simulationTimer.restart();
                    }
                    else if (event.key.code == sf::Keyboard::E) {
                        plate.exportToCSV("plate_data.csv");
                        std::cout << "Data exported to plate_data.csv" << std::endl;
                    }
                    // --- GIF FRAME RECORDING KEY ---
                    else if (event.key.code == sf::Keyboard::G) {
                        recording = !recording;
                        if (recording) {
                            std::filesystem::create_directories("frames");
                            // Clear frames from any previous recording so they don't get mixed in
                            for (const auto& entry : std::filesystem::directory_iterator("frames")) {
                                std::string name = entry.path().filename().string();
                                if (name.rfind("frame_", 0) == 0 && entry.path().extension() == ".png") {
                                    std::filesystem::remove(entry.path());
                                }
                            }
                            frameCount = 0;
                            captureTexture.create(window.getSize().x, window.getSize().y);
                            std::cout << "Recording frames to ./frames ..." << std::endl;
                        } else {
                            std::cout << "Stopped recording (" << frameCount << " frames saved)." << std::endl;
                        }
                    }
                }
            }

            // --- Slider Mouse Logic ---
            if (!isTyping) { // Disable slider if currently typing
                if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                    sf::Vector2f mousePos(event.mouseButton.x, event.mouseButton.y);
                    if (sliderHandle.getGlobalBounds().contains(mousePos) || sliderTrack.getGlobalBounds().contains(mousePos)) {
                        isDragging = true;
                    }
                }

                if (event.type == sf::Event::MouseButtonReleased && event.mouseButton.button == sf::Mouse::Left) {
                    isDragging = false;
                }

                if (event.type == sf::Event::MouseMoved && isDragging) {
                    float mouseX = event.mouseMove.x;
                    float trackLeft = sliderTrack.getPosition().x;
                    float trackRight = trackLeft + sliderTrack.getSize().x;

                    if (mouseX < trackLeft) mouseX = trackLeft;
                    if (mouseX > trackRight) mouseX = trackRight;

                    float sliderPercentage = (mouseX - trackLeft) / sliderTrack.getSize().x;

                    // We let setFrequency handle updating the visuals so it stays consistent!
                    setFrequency(minFreq + sliderPercentage * (maxFreq - minFreq));
                }
            }
        }

        plate.updateVibration(currentFreq);

        window.clear(sf::Color::Black);

        for (size_t i = 0; i < sand.size(); ++i) {
            sand[i].update(plate);
            points[i].position = sand[i].position;
            points[i].color = sf::Color::White;
        }

        // Update timer UI text
        float elapsed = simulationTimer.getElapsedTime().asSeconds();
        std::stringstream ss;
        ss << "Time: " << std::fixed << std::setprecision(2) << elapsed << "s | [L] to Log Data";
        timerText.setString(ss.str());

        window.draw(points);
        window.draw(sliderTrack);
        window.draw(sliderHandle);
        window.draw(freqText);
        window.draw(timerText); // Draw the timer
        window.display();

        // Save the frame we just displayed (only while recording)
        if (recording) {
            captureTexture.update(window);
            std::ostringstream name;
            name << "frames/frame_" << std::setw(4) << std::setfill('0') << frameCount++ << ".png";
            captureTexture.copyToImage().saveToFile(name.str());
        }
    }
}