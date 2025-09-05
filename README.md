# Perlin Noise Library for C++

A high-performance, production-ready C++ implementation of Perlin noise with support for 1D, 2D, and 3D noise generation, including fractal (octave) noise. This library is optimized for real-time applications, procedural generation, and scientific simulations.

## Features

- **Multi-dimensional Noise**: 1D, 2D, and 3D Perlin noise generation
- **Fractal Noise**: Configurable octave-based noise with persistence and lacunarity controls
- **High Performance**: Optimized algorithms achieving 100+ million operations per second
- **Memory Efficient**: Contiguous memory layout for optimal cache performance
- **Thread Safe**: Const methods are safe for concurrent access (no wrapper methods needed)
- **Modern C++**: C++17 compliant with constexpr functions and move semantics
- **Error Handling**: Comprehensive input validation and exception safety
- **Cross Platform**: Pure C++ with no external dependencies
- **CMake Integration**: Full CMake package support with find_package()

## Quick Start

### Building the Library

#### Using CMake (Recommended)
```bash
mkdir build && cd build
cmake ..
make
```

#### Using Make
```bash
make
```

### Installation

#### CMake Installation
```bash
mkdir build && cd build
cmake ..
make
sudo make install
```

#### Using in Your Project
```cmake
find_package(PerlinNoise CONFIG REQUIRED)
target_link_libraries(your_target PerlinNoise::noise)
```

### Basic Usage

```cpp
#include "include/noise.h"
using namespace perlin;

// Create noise generator with seed
PerlinNoise noise(12345);

// Generate 1D noise
double value1D = noise.noise(0.5);

// Generate 2D noise  
double value2D = noise.noise(0.5, 0.3);

// Generate 3D noise
double value3D = noise.noise(0.5, 0.3, 0.7);
```

## API Reference

### Constructor
```cpp
PerlinNoise(unsigned int seed = 0) noexcept;
```
Creates a new Perlin noise generator with the specified seed. The same seed will always produce the same noise pattern.

### Basic Noise Generation
```cpp
double noise(double x) const noexcept;
double noise(double x, double y) const noexcept;
double noise(double x, double y, double z) const noexcept;
```
Generate Perlin noise at the specified coordinates. Returns values in the range [-1, 1].

### Fractal Noise (Octaves)
```cpp
double octaveNoise(double x, int octaves, double persistence = 0.5, double lacunarity = 2.0) const;
double octaveNoise(double x, double y, int octaves, double persistence = 0.5, double lacunarity = 2.0) const;
double octaveNoise(double x, double y, double z, int octaves, double persistence = 0.5, double lacunarity = 2.0) const;
```
Generate fractal noise by combining multiple octaves of Perlin noise.

**Parameters:**
- `octaves`: Number of noise layers to combine (1-32)
- `persistence`: Amplitude multiplier for each octave (0.0-1.0)
- `lacunarity`: Frequency multiplier for each octave (>0.0)

### Noise Map Generation
```cpp
std::vector<double> generateNoiseMap1D(int width, double scale = 0.1, int octaves = 4, double persistence = 0.5, double lacunarity = 2.0) const;
std::vector<double> generateNoiseMap2D(int width, int height, double scale = 0.1, int octaves = 4, double persistence = 0.5, double lacunarity = 2.0) const;
```
Generate 1D or 2D noise maps with contiguous memory layout. For 2D maps, access elements using `map[y * width + x]`.

## Performance Characteristics

The library is optimized for high-performance applications:

- **1D Noise**: ~119 million operations/second
- **2D Noise**: ~63 million operations/second  
- **3D Noise**: ~39 million operations/second
- **Memory Layout**: Contiguous arrays for optimal cache performance
- **Thread Safety**: Const methods are thread-safe for concurrent access
- **Constexpr Functions**: Core math helpers are constexpr for compile-time evaluation
- **Optimized Data Types**: Uses std::uint8_t for permutation table and bit masking

## Examples

### Terrain Generation
```cpp
#include "include/noise.h"
using namespace perlin;

// Create noise generator
PerlinNoise noise(42);

// Generate terrain heightmap
int width = 1024, height = 1024;
auto heightmap = noise.generateNoiseMap2D(width, height, 0.01, 6, 0.5, 2.0);

// Access height at position (x, y)
double height = heightmap[y * width + x];
```

### Texture Generation
```cpp
// Generate cloud-like texture
PerlinNoise cloudNoise(123);
auto cloudMap = cloudNoise.generateNoiseMap2D(512, 512, 0.02, 4, 0.6, 2.0);

// Generate marble texture
PerlinNoise marbleNoise(456);
auto marbleMap = marbleNoise.generateNoiseMap2D(512, 512, 0.05, 3, 0.4, 1.8);
```

### Animation
```cpp
// Animate noise over time
PerlinNoise noise(789);
for (double time = 0; time < 10.0; time += 0.016) {
    double value = noise.noise(time * 0.5, 0.0, 0.0);
    // Use value for animation
}
```

## Parameter Tuning Guide

### Scale
Controls the "zoom" level of the noise:
- **Small values** (0.001-0.01): Large-scale features, terrain
- **Medium values** (0.01-0.1): Medium-scale details, textures
- **Large values** (0.1-1.0): Fine details, high-frequency patterns

### Octaves
Number of noise layers combined:
- **1-2**: Smooth, simple patterns
- **3-4**: Natural-looking complexity
- **5-8**: Highly detailed, realistic patterns
- **9+**: Very fine detail (may be slow)

### Persistence
Controls how much each octave contributes:
- **0.0-0.3**: Very smooth, low contrast
- **0.3-0.6**: Natural-looking variation
- **0.6-1.0**: High contrast, sharp features

### Lacunarity
Controls frequency spacing between octaves:
- **1.5-2.0**: Natural-looking frequency distribution
- **2.0-3.0**: More variation in feature sizes
- **3.0+**: Very irregular patterns

## Error Handling

The library provides comprehensive error handling:

```cpp
try {
    // Invalid parameters will throw exceptions
    auto noiseMap = noise.generateNoiseMap2D(-100, 100, 0.1, 4, 0.5, 2.0);
} catch (const std::invalid_argument& e) {
    std::cerr << "Error: " << e.what() << std::endl;
}
```

**Common exceptions:**
- `std::invalid_argument`: Invalid parameters (negative dimensions, invalid ranges)
- `std::bad_alloc`: Insufficient memory for large noise maps

## Thread Safety

The library is designed for multi-threaded applications:

```cpp
// Safe: Multiple threads can call const methods simultaneously
PerlinNoise noise(123);
double value1 = noise.noise(0.5);        // Thread-safe
double value2 = noise.noise(0.5, 0.3);   // Thread-safe

// Each thread should have its own instance for non-const operations
PerlinNoise threadNoise(threadId);
```

**Note**: The library removed redundant "thread-safe" wrapper methods since const methods are inherently thread-safe. This simplifies the API while maintaining the same safety guarantees.

## Integration

### CMake Integration
```cmake
# Find the package
find_package(PerlinNoise CONFIG REQUIRED)

# Link to your target
target_link_libraries(your_target PerlinNoise::noise)
```

### Subdirectory Integration
```cmake
# Add to your CMakeLists.txt
add_subdirectory(path/to/noise)
target_link_libraries(your_target noise)
```

### Manual Integration
```bash
# Compile the library
g++ -std=c++17 -O2 -c src/noise.cpp -o noise.o
ar rcs libnoise.a noise.o

# Link with your project
g++ -std=c++17 -O2 your_code.cpp -L. -lnoise
```

## Applications

This library is suitable for:

- **Game Development**: Procedural terrain, textures, and effects
- **Computer Graphics**: Texture synthesis and procedural modeling
- **Scientific Simulation**: Natural phenomena modeling
- **Data Visualization**: Smooth interpolation and visualization
- **Audio Processing**: Procedural audio generation
- **Animation**: Natural-looking motion and effects

## File Structure

```
noise/
├── src/
│   ├── include/
│   │   └── noise.h           # Main header file
│   ├── noise.cpp             # Implementation
│   ├── example.cpp           # Example usage
│   └── test_production.cpp   # Test suite
├── CMakeLists.txt            # CMake build configuration
├── Makefile                  # Make build configuration
└── README.md                 # This file
```

## Requirements

- **C++17** or later
- **Compiler**: GCC 7+, Clang 5+, or MSVC 2017+
- **Dependencies**: None (pure C++ standard library)

## License

This implementation is provided under the MIT License for educational and commercial use.

## Contributing

Contributions are welcome! Please ensure:
- Code follows C++17 standards
- All tests pass
- Performance is maintained
- Documentation is updated

## Support

For questions, issues, or feature requests, please refer to the project documentation or create an issue in the project repository.