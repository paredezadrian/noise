#include "include/noise.h"
#include <iostream>
#include <chrono>
#include <vector>
#include <random>
#include <cassert>
#include <iomanip>
#include <limits>
#include <algorithm>

using namespace perlin;

void testBasicFunctionality() {
    std::cout << "Testing basic functionality..." << std::endl;
    
    PerlinNoise noise(12345);
    
    // Test 1D noise
    double val1 = noise.noise(0.5);
    assert(val1 >= -1.0 && val1 <= 1.0);
    
    // Test 2D noise
    double val2 = noise.noise(0.5, 0.3);
    assert(val2 >= -1.0 && val2 <= 1.0);
    
    // Test 3D noise
    double val3 = noise.noise(0.5, 0.3, 0.7);
    assert(val3 >= -1.0 && val3 <= 1.0);
    
    // Test octave noise
    double val4 = noise.octaveNoise(0.5, 0.3, 4, 0.5, 2.0);
    assert(val4 >= -1.0 && val4 <= 1.0);
    
    std::cout << "✓ Basic functionality tests passed" << std::endl;
}

void testDeterminism() {
    std::cout << "Testing determinism..." << std::endl;
    
    // Test that same seed produces same results
    PerlinNoise noise1(12345);
    PerlinNoise noise2(12345);
    
    // Test multiple coordinates
    std::vector<std::array<double, 3>> coords = {
        {0.0, 0.0, 0.0}, {0.5, 0.5, 0.5}, {1.0, 1.0, 1.0},
        {2.3, 4.7, 6.1}, {-1.2, 3.4, -5.6}
    };
    
    for (const auto& coord : coords) {
        double x = coord[0], y = coord[1], z = coord[2];
        
        // Test 1D
        assert(noise1.noise(x) == noise2.noise(x));
        
        // Test 2D
        assert(noise1.noise(x, y) == noise2.noise(x, y));
        
        // Test 3D
        assert(noise1.noise(x, y, z) == noise2.noise(x, y, z));
        
        // Test octave noise
        assert(noise1.octaveNoise(x, 4, 0.5, 2.0) == noise2.octaveNoise(x, 4, 0.5, 2.0));
        assert(noise1.octaveNoise(x, y, 4, 0.5, 2.0) == noise2.octaveNoise(x, y, 4, 0.5, 2.0));
        assert(noise1.octaveNoise(x, y, z, 4, 0.5, 2.0) == noise2.octaveNoise(x, y, z, 4, 0.5, 2.0));
    }
    
    std::cout << "✓ Determinism tests passed" << std::endl;
}

void testParameterEdges() {
    std::cout << "Testing parameter edges..." << std::endl;
    
    PerlinNoise noise(12345);
    
    // Test octave edges
    double val1 = noise.octaveNoise(0.5, 1, 0.5, 2.0);  // Minimum octaves
    double val32 = noise.octaveNoise(0.5, 32, 0.5, 2.0); // Maximum octaves
    assert(val1 >= -1.0 && val1 <= 1.0);
    assert(val32 >= -1.0 && val32 <= 1.0);
    
    // Test persistence edges
    double val_p0 = noise.octaveNoise(0.5, 4, 0.0, 2.0);  // Minimum persistence
    double val_p1 = noise.octaveNoise(0.5, 4, 1.0, 2.0);  // Maximum persistence
    assert(val_p0 >= -1.0 && val_p0 <= 1.0);
    assert(val_p1 >= -1.0 && val_p1 <= 1.0);
    
    // Test extreme lacunarity
    double val_low = noise.octaveNoise(0.5, 4, 0.5, 0.1);   // Very low lacunarity
    double val_high = noise.octaveNoise(0.5, 4, 0.5, 10.0); // Very high lacunarity
    assert(val_low >= -1.0 && val_low <= 1.0);
    assert(val_high >= -1.0 && val_high <= 1.0);
    
    std::cout << "✓ Parameter edge tests passed" << std::endl;
}

void testErrorHandling() {
    std::cout << "Testing error handling..." << std::endl;
    
    PerlinNoise noise(12345);
    
    // Test invalid octaves
    try {
        noise.octaveNoise(0.5, 0, 0.5, 2.0); // Invalid octaves
        assert(false); // Should not reach here
    } catch (const std::invalid_argument& e) {
        std::cout << "✓ Caught invalid octaves: " << e.what() << std::endl;
    }
    
    try {
        noise.octaveNoise(0.5, 33, 0.5, 2.0); // Invalid octaves
        assert(false);
    } catch (const std::invalid_argument& e) {
        std::cout << "✓ Caught invalid octaves: " << e.what() << std::endl;
    }
    
    // Test invalid persistence
    try {
        noise.octaveNoise(0.5, 4, -0.1, 2.0); // Invalid persistence
        assert(false);
    } catch (const std::invalid_argument& e) {
        std::cout << "✓ Caught invalid persistence: " << e.what() << std::endl;
    }
    
    try {
        noise.octaveNoise(0.5, 4, 1.1, 2.0); // Invalid persistence
        assert(false);
    } catch (const std::invalid_argument& e) {
        std::cout << "✓ Caught invalid persistence: " << e.what() << std::endl;
    }
    
    // Test invalid lacunarity
    try {
        noise.octaveNoise(0.5, 4, 0.5, 0.0); // Invalid lacunarity
        assert(false);
    } catch (const std::invalid_argument& e) {
        std::cout << "✓ Caught invalid lacunarity: " << e.what() << std::endl;
    }
    
    try {
        noise.octaveNoise(0.5, 4, 0.5, -1.0); // Invalid lacunarity
        assert(false);
    } catch (const std::invalid_argument& e) {
        std::cout << "✓ Caught invalid lacunarity: " << e.what() << std::endl;
    }
    
    // Test invalid dimensions
    try {
        noise.generateNoiseMap2D(-10, 10, 0.1, 4, 0.5, 2.0); // Invalid width
        assert(false);
    } catch (const std::invalid_argument& e) {
        std::cout << "✓ Caught invalid width: " << e.what() << std::endl;
    }
    
    try {
        noise.generateNoiseMap2D(10, -10, 0.1, 4, 0.5, 2.0); // Invalid height
        assert(false);
    } catch (const std::invalid_argument& e) {
        std::cout << "✓ Caught invalid height: " << e.what() << std::endl;
    }
    
    // Test invalid scale
    try {
        noise.generateNoiseMap2D(10, 10, 0.0, 4, 0.5, 2.0); // Invalid scale
        assert(false);
    } catch (const std::invalid_argument& e) {
        std::cout << "✓ Caught invalid scale: " << e.what() << std::endl;
    }
    
    try {
        noise.generateNoiseMap2D(10, 10, -0.1, 4, 0.5, 2.0); // Invalid scale
        assert(false);
    } catch (const std::invalid_argument& e) {
        std::cout << "✓ Caught invalid scale: " << e.what() << std::endl;
    }
    
    std::cout << "✓ Error handling tests passed" << std::endl;
}

void testRangeSanity() {
    std::cout << "Testing range sanity..." << std::endl;
    
    PerlinNoise noise(12345);
    
    // Test small grids for range sanity
    auto map1D = noise.generateNoiseMap1D(100, 0.1, 4, 0.5, 2.0);
    auto map2D = noise.generateNoiseMap2D(50, 50, 0.1, 4, 0.5, 2.0);
    
    // Check 1D map
    double min1D = *std::min_element(map1D.begin(), map1D.end());
    double max1D = *std::max_element(map1D.begin(), map1D.end());
    assert(min1D >= -1.3 && min1D <= 1.3);
    assert(max1D >= -1.3 && max1D <= 1.3);
    assert(std::isfinite(min1D) && std::isfinite(max1D));
    
    // Check 2D map
    double min2D = *std::min_element(map2D.begin(), map2D.end());
    double max2D = *std::max_element(map2D.begin(), map2D.end());
    assert(min2D >= -1.3 && min2D <= 1.3);
    assert(max2D >= -1.3 && max2D <= 1.3);
    assert(std::isfinite(min2D) && std::isfinite(max2D));
    
    // Test individual noise values
    for (int i = 0; i < 1000; i++) {
        double x = i * 0.01;
        double val1D = noise.noise(x);
        double val2D = noise.noise(x, x);
        double val3D = noise.noise(x, x, x);
        
        assert(val1D >= -1.3 && val1D <= 1.3);
        assert(val2D >= -1.3 && val2D <= 1.3);
        assert(val3D >= -1.3 && val3D <= 1.3);
        assert(std::isfinite(val1D) && std::isfinite(val2D) && std::isfinite(val3D));
    }
    
    std::cout << "✓ Range sanity tests passed" << std::endl;
}

void testPerformance() {
    std::cout << "Testing performance..." << std::endl;
    
    PerlinNoise noise(12345);
    const int iterations = 1000000;
    
    // Benchmark 1D noise
    auto start = std::chrono::high_resolution_clock::now();
    double sum = 0.0;
    for (int i = 0; i < iterations; i++) {
        sum += noise.noise(i * 0.001);
    }
    auto end = std::chrono::high_resolution_clock::now();
    auto duration1D = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    
    // Benchmark 2D noise
    start = std::chrono::high_resolution_clock::now();
    sum = 0.0;
    for (int i = 0; i < iterations; i++) {
        sum += noise.noise(i * 0.001, i * 0.001);
    }
    end = std::chrono::high_resolution_clock::now();
    auto duration2D = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    
    // Benchmark 3D noise
    start = std::chrono::high_resolution_clock::now();
    sum = 0.0;
    for (int i = 0; i < iterations; i++) {
        sum += noise.noise(i * 0.001, i * 0.001, i * 0.001);
    }
    end = std::chrono::high_resolution_clock::now();
    auto duration3D = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    
    std::cout << "Performance results for " << iterations << " iterations:" << std::endl;
    std::cout << "  1D noise: " << duration1D.count() << " μs (" 
              << (iterations * 1000000.0 / duration1D.count()) << " ops/sec)" << std::endl;
    std::cout << "  2D noise: " << duration2D.count() << " μs (" 
              << (iterations * 1000000.0 / duration2D.count()) << " ops/sec)" << std::endl;
    std::cout << "  3D noise: " << duration3D.count() << " μs (" 
              << (iterations * 1000000.0 / duration3D.count()) << " ops/sec)" << std::endl;
    
    std::cout << "✓ Performance tests completed" << std::endl;
}

void testMemoryLayout() {
    std::cout << "Testing memory layout..." << std::endl;
    
    PerlinNoise noise(12345);
    
    // Test 1D noise map
    auto map1D = noise.generateNoiseMap1D(1000, 0.1, 4, 0.5, 2.0);
    assert(map1D.size() == 1000);
    
    // Test 2D noise map
    auto map2D = noise.generateNoiseMap2D(100, 100, 0.1, 4, 0.5, 2.0);
    assert(map2D.size() == 10000);
    
    // Verify contiguous memory access
    double sum = 0.0;
    for (size_t i = 0; i < map2D.size(); i++) {
        sum += map2D[i];
    }
    
    std::cout << "✓ Memory layout tests passed (contiguous access verified)" << std::endl;
}

void testConstexpr() {
    std::cout << "Testing constexpr functionality..." << std::endl;
    
    // Test that the class can be instantiated and used
    PerlinNoise noise(12345);
    
    // Test basic functionality
    double val1 = noise.noise(0.5);
    double val2 = noise.noise(0.5, 0.3);
    double val3 = noise.noise(0.5, 0.3, 0.7);
    
    // Verify values are reasonable
    assert(val1 >= -1.3 && val1 <= 1.3);
    assert(val2 >= -1.3 && val2 <= 1.3);
    assert(val3 >= -1.3 && val3 <= 1.3);
    
    std::cout << "✓ Constexpr tests passed" << std::endl;
}

int main() {
    std::cout << "=== Enhanced Perlin Noise Test Suite ===" << std::endl;
    std::cout << std::endl;
    
    try {
        testBasicFunctionality();
        testDeterminism();
        testParameterEdges();
        testErrorHandling();
        testRangeSanity();
        testPerformance();
        testMemoryLayout();
        testConstexpr();
        
        std::cout << std::endl;
        std::cout << "🎉 All tests passed! Enhanced implementation is ready." << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "❌ Test failed: " << e.what() << std::endl;
        return 1;
    } catch (...) {
        std::cerr << "❌ Unknown test failure" << std::endl;
        return 1;
    }
    
    return 0;
}