#ifndef FINAL_PROJECT_CHLADNIPLATE_H
#define FINAL_PROJECT_CHLADNIPLATE_H

#include <vector>
#include <cmath>
#include <fstream>
#include <iostream>

// Plate shape tracker
enum class PlateShape {
    SQUARE,
    CIRCLE,
    HEXAGON,
    TRIANGLE,
    PENTAGON,
    CUSTOM_MASK
};

class ChladniPlate {
private:
    int size;
    double h;
    std::vector<std::vector<double>> grid;
    PlateShape currentShape;
    std::vector<std::vector<bool>> shapeMask;

public:
    ChladniPlate(int gridSize, double spacing);

    // Updates the plate displacement based on the biharmonic wave equation principles
    void updateVibration(double frequency);
    // Exports the current grid state to a CSV file as planned
    void exportToCSV(const std::string& filename) const;

    double getAmplitudeAt(float x, float y) const;
    int getSize() const { return size; }

    void setShape(PlateShape shape) { currentShape = shape;}
    PlateShape getShape() const { return currentShape;}

    void setCustomMask(const std::vector<std::vector<bool>>& mask);
};

#endif