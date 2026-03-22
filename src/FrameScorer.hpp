#ifndef FRAMESCORER_HPP
#define FRAMESCORER_HPP

#include "Frame.hpp"

// Forward declaration to break circular dependency
class BowlingGame;

class FrameScorerStrategy {
    public:
        virtual int score(const BowlingGame& game, unsigned int frameIndex) const = 0;
        virtual ~FrameScorerStrategy() = default;

    protected:
        static unsigned int sumOfRolls(const Frame& frame);
};

class StrikeScorerStategy : public FrameScorerStrategy {
    public:
        int score(const BowlingGame& game, const unsigned int frameIndex) const override final;
};

class SpareScorerStrategy : public FrameScorerStrategy {
    public:
        int score(const BowlingGame& game, const unsigned int frameIndex) const override final;
};

class OpenFrameScorerStrategy : public FrameScorerStrategy {
    public:
        int score(const BowlingGame& game, const unsigned int frameIndex) const override final;
};

class LastFrameScorerStrategy : public FrameScorerStrategy {
    public:
        int score(const BowlingGame& game, const unsigned int frameIndex) const override final;
};


class FrameScorer {
    public:
        FrameScorer(const FrameScorerStrategy& strategy) : m_strategy{strategy} {}
        int score(const BowlingGame& game, unsigned int frameIndex) const {
            return m_strategy.score(game, frameIndex);
        }
        ~FrameScorer() = default;

    private:
        const FrameScorerStrategy& m_strategy;
};


#endif // FRAMESCORER_HPP