#include "BowlingGame.hpp"
#include "BowlingGameParser.hpp"

#include <iostream>
#include <iomanip>
#include <sstream>

BowlingGame::BowlingGame(const std::vector<Frame>& frames)
    : m_frames(validateFrames(frames)) {}

std::vector<Frame> BowlingGame::validateFrames(const std::vector<Frame>& frames) {
    if (frames.size() != NB_FRAMES) {
        throw std::invalid_argument(
            "A BowlingGame must be initialized with exactly "
            + std::to_string(NB_FRAMES)
            + " frames, invalid number of frames: "
            + std::to_string(frames.size())
        );
    }
    return frames;
}

std::string BowlingGame::formatRoll(unsigned int pins, bool isSpare) const {
    if (isSpare) {
        return "/";
    } else if (pins == 10) {
        return "X";
    } else if (pins == 0) {
        return "-";
    } else {
        return std::to_string(pins);
    }
}

void BowlingGame::display() const {
    // Header: Frame numbers
    std::cout << "Frame |";
    for (size_t i = 1; i <= NB_FRAMES; ++i) {
        std::cout << std::setw(10) << i << " |";
    }
    std::cout << "\n";

    // Separator line
    std::cout << std::string(130, '-') << "\n";

    // Rolls line
    std::cout << "      |";
    for (size_t i = 0; i < NB_FRAMES; ++i) {
        const auto& frame = m_frames[i];
        const auto& rolls = frame.getRolls();

        if (i < 9) {
            // Frames 1-9
            if (rolls.size() == 1) {
                // Strike
                std::cout << "   | X |  ";
            } else if (rolls.size() == 2) {
                bool isSpare = frame.isSpare();
                std::cout << "   | " << formatRoll(rolls[0].getPins()) << " | ";
                std::cout << formatRoll(rolls[1].getPins(), isSpare);
            }
            std::cout << " |";
        } else {
            // Frame 10
            std::cout << " ";
            for (size_t j = 0; j < rolls.size(); ++j) {
                bool isSpare = (j > 0 && !frame.isStrike() &&
                               rolls[j-1].getPins() + rolls[j].getPins() == 10);
                std::cout << formatRoll(rolls[j].getPins(), isSpare);
                if (j < rolls.size() - 1) {
                    std::cout << " | ";
                }
            }
            for (size_t j = rolls.size(); j < 3; ++j) {
                std::cout << " |  ";
            }
        }
    }
    std::cout << "\n";

    // Separator line
    std::cout << std::string(130, '-') << "\n";

    // Scores line
    std::cout << "Score |";
    auto scores_ = scores();
    for (size_t i = 0; i < NB_FRAMES; ++i) {
        std::cout << std::setw(10) << scores_.cumulativeScores[i] << " |";
    }
    std::cout << "\n\n";
}

BowlingGame BowlingGame::fromString(std::string_view input) {
    return BowlingGameParser::parseFromString(input);
}

BowlingScoreResult BowlingGame::scores() const {
    BowlingGameScorer scorer{*this};
    return scorer.score();
}