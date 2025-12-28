#include "game/game.h"
#include <iostream>

int main(int argc, char* argv[]) {
    try {
        Game game(1280, 720, "Star Wanderer - Asteroids Clone");
        game.run();
    } catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}
