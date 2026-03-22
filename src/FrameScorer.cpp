#include "FrameScorer.hpp"
#include "BowlingGame.hpp"

unsigned int FrameScorerStrategy::sumOfRolls(const Frame& frame) {
    unsigned int total = 0;

    for (const auto& roll : frame.getRolls()) {
        total += roll.getPins();
    }

    return total;
}

int StrikeScorerStategy::score(const BowlingGame& game, const unsigned int frameIndex) const {
    unsigned int score = 10;
    unsigned int rollsToLookFor = 2;
    unsigned int nextFrameIndex = frameIndex + 1;

    while (rollsToLookFor != 0 && nextFrameIndex < BowlingGame::NB_FRAMES) {
        const auto& rolls = game.getFrames()[nextFrameIndex].getRolls();
        
        for (const auto& roll : rolls) {
            score += roll.getPins();
            --rollsToLookFor;

            if (rollsToLookFor == 0) {
                break;
            }
        }
        ++nextFrameIndex;
    }

    return score;
}

int SpareScorerStrategy::score(const BowlingGame& game, const unsigned int frameIndex) const {
    unsigned int score = 10;
    unsigned int nextFrameIndex = frameIndex + 1;

    if (nextFrameIndex < BowlingGame::NB_FRAMES) {
        const auto& rolls = game.getFrames()[nextFrameIndex].getRolls();
        
        if (!rolls.empty()) {
            score += rolls[0].getPins();
        }
    }

    return score;
}

int OpenFrameScorerStrategy::score(const BowlingGame& game, const unsigned int frameIndex) const {
    return sumOfRolls(game.getFrames()[frameIndex]);
}

int LastFrameScorerStrategy::score(const BowlingGame& game, unsigned int frameIndex) const {
    return sumOfRolls(game.getFrames()[frameIndex]);
}