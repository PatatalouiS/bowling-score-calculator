#ifndef BOWLINGGAMESCORER_HPP
#define BOWLINGGAMESCORER_HPP

#include <array>
#include "FrameScorer.hpp"

// Forward declaration
class BowlingGame;

constexpr unsigned int NB_FRAMES = 10;

struct BowlingScoreResult {
    std::array<unsigned int, NB_FRAMES> frameScores;
    std::array<unsigned int, NB_FRAMES> cumulativeScores;
    unsigned int totalScore;
};


class BowlingGameScorer {
  public:
    explicit BowlingGameScorer(const BowlingGame& game);

    BowlingScoreResult score() const;

    ~BowlingGameScorer() = default;

  private:
    const BowlingGame& m_game;

    inline static const StrikeScorerStategy strikeStrategy{};
    inline static const SpareScorerStrategy spareStrategy{};
    inline static const OpenFrameScorerStrategy openStrategy{};
    inline static const LastFrameScorerStrategy lastStrategy{};

    inline static const FrameScorer strikeScorer{strikeStrategy};
    inline static const FrameScorer spareScorer{spareStrategy};
    inline static const FrameScorer openFrameScorer{openStrategy};
    inline static const FrameScorer lastFrameScorer{lastStrategy};
};


#endif // BOWLINGGAMESCORER_HPP