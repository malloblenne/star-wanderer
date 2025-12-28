#!/bin/bash
# Build script for star-wanderer

set -e  # Exit on error

# Colors for output
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m'  # No Color

echo -e "${YELLOW}Star Wanderer Build Script${NC}"
echo "=============================="

# Check for required dependencies
echo -e "${YELLOW}Checking dependencies...${NC}"

if ! command -v cmake &> /dev/null; then
    echo "ERROR: CMake not found. Please install CMake."
    exit 1
fi

if ! pkg-config --exists sdl2; then
    echo "ERROR: SDL2 not found. Install with: sudo apt-get install libsdl2-dev"
    exit 1
fi

if ! pkg-config --exists SDL2_gfx; then
    echo "WARNING: SDL2_gfx not found. Install with: sudo apt-get install libsdl2-gfx-dev"
    echo "Continuing without SDL2_gfx support..."
fi

if ! pkg-config --exists glm; then
    echo "WARNING: GLM not found. Install with: sudo apt-get install libglm-dev"
    echo "Continuing with system GLM..."
fi

# Create build directory
echo -e "${YELLOW}Creating build directory...${NC}"
mkdir -p build
cd build

# Run CMake
echo -e "${YELLOW}Configuring CMake...${NC}"
cmake .. -DCMAKE_BUILD_TYPE=Debug

# Build
echo -e "${YELLOW}Building...${NC}"
cmake --build . --config Debug --parallel $(nproc)

# Success message
cd ..
echo -e "${GREEN}Build successful!${NC}"
echo "Run the game with: ./build/star-wanderer"
