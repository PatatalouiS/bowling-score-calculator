#ifndef BOWLING_GAME_HPP
#define BOWLING_GAME_HPP

#include <vector>
#include <string>
#include <memory>

#include "Frame.hpp"
#include "BowlingGameScorer.hpp"

class BowlingGame {

  public:

    static constexpr unsigned int NB_FRAMES = 10;

    explicit BowlingGame(const std::vector<Frame>& frames);

    ~BowlingGame() = default;

    void display() const;

    BowlingScoreResult scores() const;

    const std::vector<Frame>& getFrames() const { return m_frames; }

    static BowlingGame fromString(std::string_view input);

  private:

    const std::vector<Frame> m_frames;

    static std::vector<Frame> validateFrames(const std::vector<Frame>& frames);
    std::string formatRoll(unsigned int pins, bool isSpare = false) const;
};


#endif // BOWLING_GAME_HPP