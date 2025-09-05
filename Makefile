# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -I src

# Directories
SRC_DIR = src
BUILD_DIR = build
BIN_DIR = bin
LIB_DIR = lib

# Source files
NOISE_SRC = $(SRC_DIR)/noise.cpp
EXAMPLE_SRC = $(SRC_DIR)/example.cpp

# Object files
NOISE_OBJ = $(BUILD_DIR)/noise.o
EXAMPLE_OBJ = $(BUILD_DIR)/example.o

# Targets
LIBRARY = $(LIB_DIR)/libnoise.a
EXAMPLE = $(BIN_DIR)/example

# Default target
all: $(LIBRARY) $(EXAMPLE)

# Create directories
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BIN_DIR):
	mkdir -p $(BIN_DIR)

$(LIB_DIR):
	mkdir -p $(LIB_DIR)

# Build the library
$(LIBRARY): $(NOISE_OBJ) | $(LIB_DIR)
	ar rcs $@ $^

# Build the example
$(EXAMPLE): $(EXAMPLE_OBJ) $(LIBRARY) | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) -o $@ $< -L$(LIB_DIR) -lnoise

# Compile object files
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean build files
clean:
	rm -rf $(BUILD_DIR) $(BIN_DIR) $(LIB_DIR)

# Run the example
run: $(EXAMPLE)
	./$(EXAMPLE)

# Install (copy to /usr/local)
install: $(LIBRARY) $(EXAMPLE)
	sudo cp $(LIBRARY) /usr/local/lib/
	sudo cp $(SRC_DIR)/include/noise.h /usr/local/include/
	sudo ldconfig

# Uninstall
uninstall:
	sudo rm -f /usr/local/lib/libnoise.a
	sudo rm -f /usr/local/include/noise.h
	sudo ldconfig

.PHONY: all clean run install uninstall
