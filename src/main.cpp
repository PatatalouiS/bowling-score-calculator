#include <iostream>

#include "BowlingGameParser.hpp"
#include "BowlingGameScorer.hpp"

int main(int argc, char* argv[]) {
    try {
        auto game = BowlingGame::fromString(argv[1]);

        game.display();

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}

