#include <catch2/catch_test_macros.hpp>

#include "../src/Roll.hpp"
#include "../src/Frame.hpp"
#include "../src/BowlingGame.hpp"

// Roll

TEST_CASE("Roll valid values", "[roll]") {
    REQUIRE(Roll{0}.getPins() == 0);
    REQUIRE(Roll{5}.getPins() == 5);
    REQUIRE(Roll{10}.getPins() == 10);
}

TEST_CASE("Roll rejects pins > 10", "[roll]") {
    REQUIRE_THROWS_AS(Roll{11}, std::invalid_argument);
}

// Frame

TEST_CASE("Open frame", "[frame]") {
    Frame f{{Roll{3}, Roll{4}}};
    REQUIRE_FALSE(f.isStrike());
    REQUIRE_FALSE(f.isSpare());
}

TEST_CASE("Spare frame", "[frame]") {
    Frame f{{Roll{6}, Roll{4}}};
    REQUIRE_FALSE(f.isStrike());
    REQUIRE(f.isSpare());
}

TEST_CASE("Strike frame", "[frame]") {
    Frame f{{Roll{10}}};
    REQUIRE(f.isStrike());
}

TEST_CASE("Gutter frame", "[frame]") {
    Frame f{{Roll{0}, Roll{0}}};
    REQUIRE_FALSE(f.isStrike());
    REQUIRE_FALSE(f.isSpare());
}

TEST_CASE("Frame rejects total > 10", "[frame]") {
    REQUIRE_THROWS_AS(Frame({Roll{6}, Roll{5}}), std::invalid_argument);
}

TEST_CASE("Frame rejects empty rolls", "[frame]") {
    REQUIRE_THROWS_AS(Frame(std::vector<Roll>{}), std::invalid_argument);
}

TEST_CASE("Frame rejects 4 rolls", "[frame]") {
    REQUIRE_THROWS_AS(Frame({Roll{1}, Roll{1}, Roll{1}, Roll{1}}), std::invalid_argument);
}

// BowlingGame construction

TEST_CASE("Game rejects wrong number of frames", "[game]") {
    std::vector<Frame> tooFew(9, Frame{{Roll{1}, Roll{1}}});
    std::vector<Frame> tooMany(11, Frame{{Roll{1}, Roll{1}}});
    REQUIRE_THROWS_AS(BowlingGame(tooFew), std::invalid_argument);
    REQUIRE_THROWS_AS(BowlingGame(tooMany), std::invalid_argument);
}

// Scoring

TEST_CASE("Perfect game", "[scoring]") {
    auto result = BowlingGame::fromString("X,X,X,X,X,X,X,X,X,X,X,X").scores();
    for (unsigned int i = 0; i < 10; ++i) {
        REQUIRE(result.frameScores[i] == 30);
        REQUIRE(result.cumulativeScores[i] == 30 * (i + 1));
    }
    REQUIRE(result.totalScore == 300);
}

TEST_CASE("Gutter game", "[scoring]") {
    auto result = BowlingGame::fromString("0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0").scores();
    for (unsigned int i = 0; i < 10; ++i) {
        REQUIRE(result.frameScores[i] == 0);
    }
    REQUIRE(result.totalScore == 0);
}

TEST_CASE("All ones", "[scoring]") {
    auto result = BowlingGame::fromString("1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1").scores();
    for (unsigned int i = 0; i < 10; ++i) {
        REQUIRE(result.frameScores[i] == 2);
    }
    REQUIRE(result.totalScore == 20);
}

TEST_CASE("All spares with 5", "[scoring]") {
    auto result = BowlingGame::fromString("5,/,5,/,5,/,5,/,5,/,5,/,5,/,5,/,5,/,5,/,5").scores();
    for (unsigned int i = 0; i < 10; ++i) {
        REQUIRE(result.frameScores[i] == 15);
    }
    REQUIRE(result.totalScore == 150);
}

TEST_CASE("Spare then 3 then zeros", "[scoring]") {
    auto result = BowlingGame::fromString("7,/,3,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0").scores();
    REQUIRE(result.frameScores[0] == 13);
    REQUIRE(result.frameScores[1] == 3);
    REQUIRE(result.cumulativeScores[1] == 16);
    REQUIRE(result.totalScore == 16);
}

TEST_CASE("Strike then 3,4 then zeros", "[scoring]") {
    auto result = BowlingGame::fromString("X,3,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0").scores();
    REQUIRE(result.frameScores[0] == 17);
    REQUIRE(result.frameScores[1] == 7);
    REQUIRE(result.totalScore == 24);
}

TEST_CASE("Double strike", "[scoring]") {
    auto result = BowlingGame::fromString("X,X,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0").scores();
    REQUIRE(result.frameScores[0] == 20);
    REQUIRE(result.frameScores[1] == 10);
    REQUIRE(result.totalScore == 30);
}

TEST_CASE("Three strikes in a row", "[scoring]") {
    auto result = BowlingGame::fromString("X,X,X,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0").scores();
    REQUIRE(result.frameScores[0] == 30);
    REQUIRE(result.frameScores[1] == 20);
    REQUIRE(result.frameScores[2] == 10);
    REQUIRE(result.totalScore == 60);
}

TEST_CASE("Spare on 9th gets bonus from 10th", "[scoring]") {
    auto result = BowlingGame::fromString("0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,6,/,8,1").scores();
    REQUIRE(result.frameScores[8] == 18);
    REQUIRE(result.frameScores[9] == 9);
    REQUIRE(result.totalScore == 27);
}

TEST_CASE("Strike on 9th gets bonus from 10th", "[scoring]") {
    auto result = BowlingGame::fromString("0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,X,3,5").scores();
    REQUIRE(result.frameScores[8] == 18);
    REQUIRE(result.totalScore == 26);
}

TEST_CASE("Mixed game", "[scoring]") {
    // 3,4 | 6,/ | X | 1,3 | 0,0 | 7,/ | X | X | 2,3 | 4,/,8
    auto result = BowlingGame::fromString("3,4,6,/,X,1,3,0,0,7,/,X,X,2,3,4,/,8").scores();

    REQUIRE(result.frameScores[0] == 7);
    REQUIRE(result.frameScores[1] == 20);  // spare + next strike
    REQUIRE(result.frameScores[2] == 14);
    REQUIRE(result.frameScores[3] == 4);
    REQUIRE(result.frameScores[4] == 0);
    REQUIRE(result.frameScores[5] == 20);
    REQUIRE(result.frameScores[6] == 22);  // strike + 10 + 2
    REQUIRE(result.frameScores[7] == 15);
    REQUIRE(result.frameScores[8] == 5);
    REQUIRE(result.frameScores[9] == 18);

    REQUIRE(result.cumulativeScores[0] == 7);
    REQUIRE(result.cumulativeScores[1] == 27);
    REQUIRE(result.cumulativeScores[2] == 41);
    REQUIRE(result.cumulativeScores[3] == 45);
    REQUIRE(result.cumulativeScores[4] == 45);
    REQUIRE(result.cumulativeScores[5] == 65);
    REQUIRE(result.cumulativeScores[6] == 87);
    REQUIRE(result.cumulativeScores[7] == 102);
    REQUIRE(result.cumulativeScores[8] == 107);
    REQUIRE(result.cumulativeScores[9] == 125);
    REQUIRE(result.totalScore == 125);
}

// 10th frame variants

TEST_CASE("10th frame open", "[scoring][10th]") {
    auto result = BowlingGame::fromString("0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,3,4").scores();
    REQUIRE(result.frameScores[9] == 7);
    REQUIRE(result.totalScore == 7);
}

TEST_CASE("10th frame spare + bonus", "[scoring][10th]") {
    auto result = BowlingGame::fromString("0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,7,/,5").scores();
    REQUIRE(result.frameScores[9] == 15);
    REQUIRE(result.totalScore == 15);
}

TEST_CASE("10th frame spare + strike", "[scoring][10th]") {
    auto result = BowlingGame::fromString("0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,7,/,X").scores();
    REQUIRE(result.frameScores[9] == 20);
    REQUIRE(result.totalScore == 20);
}

TEST_CASE("10th frame strike + spare", "[scoring][10th]") {
    auto result = BowlingGame::fromString("0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,X,7,/").scores();
    REQUIRE(result.frameScores[9] == 20);
}

TEST_CASE("10th frame strike + two normals", "[scoring][10th]") {
    auto result = BowlingGame::fromString("0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,X,3,4").scores();
    REQUIRE(result.frameScores[9] == 17);
}

TEST_CASE("10th frame three strikes", "[scoring][10th]") {
    auto result = BowlingGame::fromString("0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,X,X,X").scores();
    REQUIRE(result.frameScores[9] == 30);
    REQUIRE(result.totalScore == 30);
}

// Parsing errors

TEST_CASE("Rejects invalid token", "[parsing]") {
    REQUIRE_THROWS(BowlingGame::fromString("X,X,X,X,X,X,X,X,X,X,X,Z"));
    REQUIRE_THROWS(BowlingGame::fromString("hello,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0"));
}

TEST_CASE("Rejects leading spare", "[parsing]") {
    REQUIRE_THROWS(BowlingGame::fromString("/,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0"));
    REQUIRE_THROWS(BowlingGame::fromString("0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,/,0,0"));
}

TEST_CASE("Rejects too few rolls", "[parsing]") {
    REQUIRE_THROWS(BowlingGame::fromString("X,X,X"));
}

TEST_CASE("Rejects empty input", "[parsing]") {
    REQUIRE_THROWS(BowlingGame::fromString(""));
}

TEST_CASE("Rejects strike mid-frame", "[parsing]") {
    REQUIRE_THROWS(BowlingGame::fromString("3,X,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0"));
}

TEST_CASE("Handles spaces around tokens", "[parsing]") {
    auto result = BowlingGame::fromString(" X , X , X , X , X , X , X , X , X , X , X , X ").scores();
    REQUIRE(result.totalScore == 300);
}

TEST_CASE("Rejects double commas", "[parsing]") {
    REQUIRE_THROWS(BowlingGame::fromString("X,,X,X,X,X,X,X,X,X,X,X"));
}
