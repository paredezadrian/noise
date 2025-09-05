#include "include/noise.h"
#include <iostream>
#include <iomanip>
#include <fstream>

using namespace perlin;

void printNoiseMap(const std::vector<double>& noiseMap, int width, int height) {
    const char* chars = " .:-=+*#%@";
    int numChars = 10;
    
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            double value = noiseMap[y * width + x];
            // Normalize value from [-1, 1] to [0, 1] then to [0, numChars-1]
            int index = static_cast<int>((value + 1.0) * 0.5 * (numChars - 1));
            index = std::max(0, std::min(numChars - 1, index));
            std::cout << chars[index];
        }
        std::cout << std::endl;
    }
}

void saveNoiseMapToFile(const std::vector<double>& noiseMap, int width, int height, const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file " << filename << std::endl;
        return;
    }
    
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            file << std::fixed << std::setprecision(6) << noiseMap[y * width + x];
            if (x < width - 1) {
                file << ",";
            }
        }
        file << std::endl;
    }
    
    file.close();
    std::cout << "Noise map saved to " << filename << std::endl;
}

int main() {
    // Create Perlin noise generator with seed
    PerlinNoise noise(12345);
    
    std::cout << "=== Perlin Noise Example ===" << std::endl;
    std::cout << std::endl;
    
    // 1D noise example
    std::cout << "1D Noise (10 samples):" << std::endl;
    for (int i = 0; i < 10; i++) {
        double x = i * 0.1;
        double value = noise.noise(x);
        std::cout << "x=" << std::fixed << std::setprecision(1) << x 
                  << ", noise=" << std::fixed << std::setprecision(4) << value << std::endl;
    }
    std::cout << std::endl;
    
    // 2D noise example
    std::cout << "2D Noise (5x5 grid):" << std::endl;
    for (int y = 0; y < 5; y++) {
        for (int x = 0; x < 5; x++) {
            double value = noise.noise(x * 0.2, y * 0.2);
            std::cout << std::fixed << std::setprecision(3) << std::setw(6) << value;
        }
        std::cout << std::endl;
    }
    std::cout << std::endl;
    
    // Octave noise (fractal noise) example
    std::cout << "2D Octave Noise (5x5 grid, 4 octaves):" << std::endl;
    for (int y = 0; y < 5; y++) {
        for (int x = 0; x < 5; x++) {
            double value = noise.octaveNoise(x * 0.1, y * 0.1, 4, 0.5, 2.0);
            std::cout << std::fixed << std::setprecision(3) << std::setw(6) << value;
        }
        std::cout << std::endl;
    }
    std::cout << std::endl;
    
    // Generate larger noise map for visualization
    std::cout << "Generating 50x20 noise map for visualization..." << std::endl;
    int width = 50, height = 20;
    auto noiseMap = noise.generateNoiseMap2D(width, height, 0.1, 4, 0.5, 2.0);
    
    std::cout << "Noise map visualization (using ASCII characters):" << std::endl;
    printNoiseMap(noiseMap, width, height);
    std::cout << std::endl;
    
    // Save noise map to CSV file
    saveNoiseMapToFile(noiseMap, width, height, "noise_map.csv");
    
    // 3D noise example
    std::cout << "3D Noise (3x3x3 cube):" << std::endl;
    for (int z = 0; z < 3; z++) {
        std::cout << "z=" << z << ":" << std::endl;
        for (int y = 0; y < 3; y++) {
            for (int x = 0; x < 3; x++) {
                double value = noise.noise(x * 0.3, y * 0.3, z * 0.3);
                std::cout << std::fixed << std::setprecision(3) << std::setw(6) << value;
            }
            std::cout << std::endl;
        }
        std::cout << std::endl;
    }
    
    return 0;
}
