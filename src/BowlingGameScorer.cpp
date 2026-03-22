#include "BowlingGameScorer.hpp"
#include "BowlingGame.hpp"

BowlingGameScorer::BowlingGameScorer(const BowlingGame& game) : m_game{game} {}

BowlingScoreResult BowlingGameScorer::score() const {
    BowlingScoreResult result{};

    for (unsigned int frameIndex = 0; frameIndex < BowlingGame::NB_FRAMES - 1; ++frameIndex) {
        const auto& frame = m_game.getFrames()[frameIndex];
        unsigned int frameScore = 0;

        if (frame.isStrike()) {
            frameScore = BowlingGameScorer::strikeScorer.score(m_game, frameIndex);
        } else if (frame.isSpare()) {
            frameScore = BowlingGameScorer::spareScorer.score(m_game, frameIndex);
        } else {
            frameScore = BowlingGameScorer::openFrameScorer.score(m_game, frameIndex);
        }
        result.frameScores[frameIndex] = frameScore;
    }

    result.frameScores[BowlingGame::NB_FRAMES - 1] = BowlingGameScorer::lastFrameScorer.score(m_game, BowlingGame::NB_FRAMES - 1);

    unsigned int cumulativeScore = 0;
    for (unsigned int i = 0; i < BowlingGame::NB_FRAMES;
            ++i) {
            cumulativeScore += result.frameScores[i];
            result.cumulativeScores[i] = cumulativeScore;
        }
    result.totalScore = cumulativeScore;

    return result;
}