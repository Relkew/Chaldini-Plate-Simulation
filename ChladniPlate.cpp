#include "ChladniPlate.h"

ChladniPlate::ChladniPlate(int gridSize, double spacing)
    : size(gridSize), h(spacing), grid(gridSize, std::vector<double>(gridSize, 0.0)), currentShape(PlateShape::SQUARE) {}

void ChladniPlate::updateVibration(double frequency) {
    // In actual rigid plates, the wave number k scales with the square root of the frequency.
    double baseWaveNumber = std::sqrt(frequency);

    // Derived values for rectangular standing waves
    double n = baseWaveNumber * 0.3;
    double m = n * 0.6;

    // --- PENTAGON PRECOMPUTATIONS ---
    double segmentAngle = M_PI * 2.0 / 5.0;
    double n_pen = baseWaveNumber * 0.4;
    double m_pen = n_pen * 0.6;
    double n_pi = n_pen * M_PI;
    double m_pi = m_pen * M_PI;

    // Precompute the 5 directional vectors for the pentagon to save ~4.9M trig calls per frame
    double cosA[5], sinA[5];
    for (int k = 0; k < 5; ++k) {
        cosA[k] = std::cos(k * segmentAngle);
        sinA[k] = std::sin(k * segmentAngle);
    }
    // --------------------------------

    for (int i = 0; i < size; ++i) {
        for (int j = 0; j < size; ++j) {
            double x = (double)i / size;
            double y = (double)j / size;
            double cx = x - 0.5;
            double cy = y - 0.5;

            if (currentShape == PlateShape::SQUARE) {
                grid[i][j] = std::cos(n * M_PI * x) * std::cos(m * M_PI * y) +
                             std::cos(m * M_PI * x) * std::cos(n * M_PI * y);

            } else if (currentShape == PlateShape::CIRCLE) {
                double dx = x - 0.5;
                double dy = y - 0.5;
                double r = std::sqrt(dx * dx + dy * dy) * 2.0;
                double theta = std::atan2(dy, dx);

                if (r <= 1.0) {
                    int angularNodes = static_cast<int>(n) % 10;
                    double k_val = baseWaveNumber * 0.3 * M_PI;
                    grid[i][j] = jn(angularNodes, k_val * r) * std::cos(angularNodes * theta);
                } else {
                    grid[i][j] = 0.0;
                }

            } else if (currentShape == PlateShape::TRIANGLE) {
                double R = 0.45; //Circumradius

                if (cy <= R / 2.0 && cx >= -(cy + R) / 1.73205 && cx <= (cy + R) / 1.73205) {
                    double u1 = cx;
                    double u2 = -0.5 * cx + 0.866025 * cy;
                    double u3 = -0.5 * cx - 0.866025 * cy;

                    double n_tri = baseWaveNumber * 0.4;
                    double m_tri = n_tri * 0.6;

                    double wave1 = std::cos(n_tri * M_PI * u1) * std::cos(m_tri * M_PI * (u2 - u3));
                    double wave2 = std::cos(n_tri * M_PI * u2) * std::cos(m_tri * M_PI * (u3 - u1));
                    double wave3 = std::cos(n_tri * M_PI * u3) * std::cos(m_tri * M_PI * (u1 - u2));

                    grid[i][j] = wave1 + wave2 + wave3;
                } else {
                    grid[i][j] = 0.0;
                }

            } else if (currentShape == PlateShape::PENTAGON) {
                double R = 0.45;

                // Conversion to Polar Coordinates for bounding box
                double angle = std::atan2(cy, cx) + M_PI / 2.0;
                if (angle < 0) angle += 2 * M_PI;

                double localAngle = std::fmod(angle, segmentAngle) - segmentAngle / 2.0;
                double r_bound = (R * std::cos(segmentAngle / 2.0)) / std::cos(localAngle);
                double r = std::sqrt(cx * cx + cy * cy);

                if (r <= r_bound) {
                    double waveSum = 0.0;

                    // 5-fold cross-coupled wave equation (Optimized)
                    for (int k = 0; k < 5; ++k) {
                        int idx1 = k;
                        int idx2 = (k + 1) % 5;
                        int idx3 = (k + 4) % 5;

                        double u1 = cx * cosA[idx1] + cy * sinA[idx1];
                        double u2 = cx * cosA[idx2] + cy * sinA[idx2];
                        double u3 = cx * cosA[idx3] + cy * sinA[idx3];

                        waveSum += std::cos(n_pi * u1) * std::cos(m_pi * (u2 - u3));
                    }
                    grid[i][j] = waveSum;
                } else {
                    grid[i][j] = 0.0;
                }

            } else if (currentShape == PlateShape::HEXAGON) {
                double abs_dx = std::abs(x - 0.5);
                double abs_dy = std::abs(y - 0.5);
                double R = 0.45;

                if (abs_dx <= R * 0.866025 && (abs_dy + abs_dx * 0.57735) <= R) {
                    double u1 = cx;
                    double u2 = -0.5 * cx + 0.866025 * cy;
                    double u3 = -0.5 * cx - 0.866025 * cy;

                    double n_hex = baseWaveNumber * 0.4;
                    double m_hex = n_hex * 0.6;

                    double wave1 = std::cos(n_hex * M_PI * u1) * std::cos(m_hex * M_PI * (u2 - u3));
                    double wave2 = std::cos(n_hex * M_PI * u2) * std::cos(m_hex * M_PI * (u3 - u1));
                    double wave3 = std::cos(n_hex * M_PI * u3) * std::cos(m_hex * M_PI * (u1 - u2));

                    grid[i][j] = wave1 + wave2 + wave3;
                } else {
                    grid[i][j] = 0.0;
                }

            } else if (currentShape == PlateShape::CUSTOM_MASK) {
                if (!shapeMask.empty() && shapeMask[i][j]) {
                    grid[i][j] = std::cos(n * M_PI * x) * std::cos(m * M_PI * y) +
                                 std::cos(m * M_PI * x) * std::cos(n * M_PI * y);
                } else {
                    grid[i][j] = 0.0;
                }
            }
        }
    }
}

double ChladniPlate::getAmplitudeAt(float x, float y) const {
    int ix = static_cast<int>(x);
    int iy = static_cast<int>(y);
    if (ix >= 0 && ix < size && iy >= 0 && iy < size) {
        return grid[ix][iy];
    }
    return 0.0;
}

void ChladniPlate::exportToCSV(const std::string& filename) const {
    std::ofstream file(filename);
    for (const auto& row : grid) {
        for (size_t i = 0; i < row.size(); ++i) {
            file << row[i] << (i == row.size() - 1 ? "" : ",");
        }
        file << "\n";
    }
    file.close();
}

void ChladniPlate::setCustomMask(const std::vector<std::vector<bool>>& mask) {
    shapeMask = mask;
}