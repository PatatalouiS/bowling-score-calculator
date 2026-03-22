#ifndef BOWLING_GAME_PARSER_HPP
#define BOWLING_GAME_PARSER_HPP

#include "BowlingGame.hpp"


namespace BowlingGameParser {

    BowlingGame parseFromString(const std::string_view input);

} // namespace BowlingGameParser



#endif // BOWLING_GAME_PARSER_HPP