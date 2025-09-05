#ifndef NOISE_H
#define NOISE_H

#include <array>
#include <cstdint>
#include <vector>
#include <stdexcept>

namespace perlin {

class PerlinNoise {
public:
    // Constructor with optional seed
    explicit PerlinNoise(std::uint32_t seed = 0) noexcept;
    
    // Non-copyable but movable
    PerlinNoise(const PerlinNoise&) = delete;
    PerlinNoise& operator=(const PerlinNoise&) = delete;
    PerlinNoise(PerlinNoise&&) = default;
    PerlinNoise& operator=(PerlinNoise&&) = default;
    
    // Generate 1D noise - optimized implementation
    double noise(double x) const noexcept;
    
    // Generate 2D noise - optimized implementation  
    double noise(double x, double y) const noexcept;
    
    // Generate 3D noise
    double noise(double x, double y, double z) const noexcept;
    
    // Generate octave noise (fractal noise) with validation
    double octaveNoise(double x, int octaves, double persistence = 0.5, double lacunarity = 2.0) const;
    double octaveNoise(double x, double y, int octaves, double persistence = 0.5, double lacunarity = 2.0) const;
    double octaveNoise(double x, double y, double z, int octaves, double persistence = 0.5, double lacunarity = 2.0) const;
    
    // Generate noise map with contiguous memory layout
    std::vector<double> generateNoiseMap1D(int width, double scale = 0.1, int octaves = 4, double persistence = 0.5, double lacunarity = 2.0) const;
    std::vector<double> generateNoiseMap2D(int width, int height, double scale = 0.1, int octaves = 4, double persistence = 0.5, double lacunarity = 2.0) const;

private:
    // Permutation table - using array for better performance
    std::array<std::uint8_t, 512> perm_;
    
    // Gradient vectors for 3D - 32 entries (16 duplicated)
    static constexpr std::array<std::array<double, 3>, 32> gradients3D = {{
        {{1, 1, 0}}, {{-1, 1, 0}}, {{1, -1, 0}}, {{-1, -1, 0}},
        {{1, 0, 1}}, {{-1, 0, 1}}, {{1, 0, -1}}, {{-1, 0, -1}},
        {{0, 1, 1}}, {{0, -1, 1}}, {{0, 1, -1}}, {{0, -1, -1}},
        {{1, 1, 0}}, {{-1, 1, 0}}, {{0, -1, 1}}, {{0, -1, -1}},
        {{1, 1, 0}}, {{-1, 1, 0}}, {{1, -1, 0}}, {{-1, -1, 0}},
        {{1, 0, 1}}, {{-1, 0, 1}}, {{1, 0, -1}}, {{-1, 0, -1}},
        {{0, 1, 1}}, {{0, -1, 1}}, {{0, 1, -1}}, {{0, -1, -1}},
        {{1, 1, 0}}, {{-1, 1, 0}}, {{0, -1, 1}}, {{0, -1, -1}}
    }};
    
    // Fade function for smooth interpolation - constexpr for compile-time evaluation
    static constexpr inline double fade(double t) noexcept {
        return t * t * t * (t * (t * 6.0 - 15.0) + 10.0);
    }
    
    // Linear interpolation - constexpr
    static constexpr inline double lerp(double t, double a, double b) noexcept {
        return a + t * (b - a);
    }
    
    // 1D gradient function
    static constexpr inline double grad1D(int h, double x) noexcept {
        return (h & 1) ? -x : x;
    }
    
    // Dot product for 3D gradients - optimized
    static constexpr inline double dot3(const std::array<double, 3>& g, double x, double y, double z) noexcept {
        return g[0] * x + g[1] * y + g[2] * z;
    }
    
    // Hash function to get permutation index - optimized
    constexpr inline int hash(int x) const noexcept {
        return perm_[x & 255];
    }
    
    constexpr inline int hash(int x, int y) const noexcept {
        return perm_[perm_[x & 255] + (y & 255)];
    }
    
    constexpr inline int hash(int x, int y, int z) const noexcept {
        return perm_[perm_[perm_[x & 255] + (y & 255)] + (z & 255)];
    }
    
    // Input validation
    void validateOctaveParams(int octaves, double persistence, double lacunarity) const;
};

} // namespace perlin

#endif // NOISE_H