#include "include/noise.h"
#include <random>
#include <algorithm>

namespace perlin {

PerlinNoise::PerlinNoise(std::uint32_t seed) noexcept {
    // Initialize permutation table with Fisher-Yates shuffle
    std::array<std::uint8_t, 256> temp;
    for (int i = 0; i < 256; i++) {
        temp[i] = static_cast<std::uint8_t>(i);
    }
    
    // Fisher-Yates shuffle using seed
    std::mt19937 gen(seed);
    for (int i = 255; i > 0; i--) {
        std::uniform_int_distribution<int> dist(0, i);
        int j = dist(gen);
        std::swap(temp[i], temp[j]);
    }
    
    // Copy to main array and duplicate
    for (int i = 0; i < 256; i++) {
        perm_[i] = temp[i];
        perm_[256 + i] = temp[i];
    }
}

void PerlinNoise::validateOctaveParams(int octaves, double persistence, double lacunarity) const {
    if (octaves < 1 || octaves > 32) {
        throw std::invalid_argument("Octaves must be between 1 and 32");
    }
    if (persistence < 0.0 || persistence > 1.0) {
        throw std::invalid_argument("Persistence must be between 0.0 and 1.0");
    }
    if (lacunarity <= 0.0) {
        throw std::invalid_argument("Lacunarity must be positive");
    }
}

double PerlinNoise::noise(double x) const noexcept {
    // Optimized 1D noise using 3D gradients with z=0
    int X = static_cast<int>(x) & 255;
    x -= static_cast<int>(x);
    
    double u = fade(x);
    
    int h1 = hash(X);
    int h2 = hash(X + 1);
    
    return lerp(u, grad1D(h1, x), grad1D(h2, x - 1));
}

double PerlinNoise::noise(double x, double y) const noexcept {
    // Optimized 2D noise using 3D gradients with z=0
    int X = static_cast<int>(x) & 255;
    int Y = static_cast<int>(y) & 255;
    
    x -= static_cast<int>(x);
    y -= static_cast<int>(y);
    
    double u = fade(x);
    double v = fade(y);
    
    int h1 = hash(X, Y);
    int h2 = hash(X + 1, Y);
    int h3 = hash(X, Y + 1);
    int h4 = hash(X + 1, Y + 1);
    
    const auto& g1 = gradients3D[h1 & 31];
    const auto& g2 = gradients3D[h2 & 31];
    const auto& g3 = gradients3D[h3 & 31];
    const auto& g4 = gradients3D[h4 & 31];
    
    return lerp(v, lerp(u, dot3(g1, x, y, 0), dot3(g2, x - 1, y, 0)),
                   lerp(u, dot3(g3, x, y - 1, 0), dot3(g4, x - 1, y - 1, 0)));
}

double PerlinNoise::noise(double x, double y, double z) const noexcept {
    // Find unit cube that contains the point
    int X = static_cast<int>(x) & 255;
    int Y = static_cast<int>(y) & 255;
    int Z = static_cast<int>(z) & 255;
    
    // Find relative x, y, z of point in cube
    x -= static_cast<int>(x);
    y -= static_cast<int>(y);
    z -= static_cast<int>(z);
    
    // Compute fade curves for each coordinate
    double u = fade(x);
    double v = fade(y);
    double w = fade(z);
    
    // Hash coordinates of the 8 cube corners
    int h1 = hash(X, Y, Z);
    int h2 = hash(X + 1, Y, Z);
    int h3 = hash(X, Y + 1, Z);
    int h4 = hash(X + 1, Y + 1, Z);
    int h5 = hash(X, Y, Z + 1);
    int h6 = hash(X + 1, Y, Z + 1);
    int h7 = hash(X, Y + 1, Z + 1);
    int h8 = hash(X + 1, Y + 1, Z + 1);
    
    const auto& g1 = gradients3D[h1 & 31];
    const auto& g2 = gradients3D[h2 & 31];
    const auto& g3 = gradients3D[h3 & 31];
    const auto& g4 = gradients3D[h4 & 31];
    const auto& g5 = gradients3D[h5 & 31];
    const auto& g6 = gradients3D[h6 & 31];
    const auto& g7 = gradients3D[h7 & 31];
    const auto& g8 = gradients3D[h8 & 31];
    
    // And add blended results from 8 corners of the cube
    return lerp(w, lerp(v, lerp(u, dot3(g1, x, y, z),
                                   dot3(g2, x - 1, y, z)),
                           lerp(u, dot3(g3, x, y - 1, z),
                                   dot3(g4, x - 1, y - 1, z))),
                   lerp(v, lerp(u, dot3(g5, x, y, z - 1),
                                   dot3(g6, x - 1, y, z - 1)),
                           lerp(u, dot3(g7, x, y - 1, z - 1),
                                   dot3(g8, x - 1, y - 1, z - 1))));
}

double PerlinNoise::octaveNoise(double x, int octaves, double persistence, double lacunarity) const {
    validateOctaveParams(octaves, persistence, lacunarity);
    
    double total = 0.0;
    double frequency = 1.0;
    double amplitude = 1.0;
    double maxValue = 0.0;
    
    for (int i = 0; i < octaves; i++) {
        total += noise(x * frequency) * amplitude;
        maxValue += amplitude;
        amplitude *= persistence;
        frequency *= lacunarity;
    }
    
    return maxValue > 0.0 ? total / maxValue : 0.0;
}

double PerlinNoise::octaveNoise(double x, double y, int octaves, double persistence, double lacunarity) const {
    validateOctaveParams(octaves, persistence, lacunarity);
    
    double total = 0.0;
    double frequency = 1.0;
    double amplitude = 1.0;
    double maxValue = 0.0;
    
    for (int i = 0; i < octaves; i++) {
        total += noise(x * frequency, y * frequency) * amplitude;
        maxValue += amplitude;
        amplitude *= persistence;
        frequency *= lacunarity;
    }
    
    return maxValue > 0.0 ? total / maxValue : 0.0;
}

double PerlinNoise::octaveNoise(double x, double y, double z, int octaves, double persistence, double lacunarity) const {
    validateOctaveParams(octaves, persistence, lacunarity);
    
    double total = 0.0;
    double frequency = 1.0;
    double amplitude = 1.0;
    double maxValue = 0.0;
    
    for (int i = 0; i < octaves; i++) {
        total += noise(x * frequency, y * frequency, z * frequency) * amplitude;
        maxValue += amplitude;
        amplitude *= persistence;
        frequency *= lacunarity;
    }
    
    return maxValue > 0.0 ? total / maxValue : 0.0;
}

std::vector<double> PerlinNoise::generateNoiseMap1D(int width, double scale, int octaves, double persistence, double lacunarity) const {
    if (width <= 0) {
        throw std::invalid_argument("Width must be positive");
    }
    if (scale <= 0.0) {
        throw std::invalid_argument("Scale must be positive");
    }
    
    validateOctaveParams(octaves, persistence, lacunarity);
    
    std::vector<double> noiseMap(width);
    
    for (int x = 0; x < width; x++) {
        noiseMap[x] = octaveNoise(x * scale, octaves, persistence, lacunarity);
    }
    
    return noiseMap;
}

std::vector<double> PerlinNoise::generateNoiseMap2D(int width, int height, double scale, int octaves, double persistence, double lacunarity) const {
    if (width <= 0 || height <= 0) {
        throw std::invalid_argument("Width and height must be positive");
    }
    if (scale <= 0.0) {
        throw std::invalid_argument("Scale must be positive");
    }
    
    validateOctaveParams(octaves, persistence, lacunarity);
    
    std::vector<double> noiseMap(width * height);
    
    for (int y = 0; y < height; y++) {
        int row = y * width;
        for (int x = 0; x < width; x++) {
            noiseMap[row + x] = octaveNoise(x * scale, y * scale, octaves, persistence, lacunarity);
        }
    }
    
    return noiseMap;
}

} // namespace perlin