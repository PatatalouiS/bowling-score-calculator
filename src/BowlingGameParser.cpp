
#include "BowlingGameParser.hpp"
#include "Overloaded.hpp"

#include <iostream>

namespace {

constexpr const char* STRIKE_TOKEN = "X";
constexpr const char* SPARE_TOKEN = "/";

struct Pins {
    unsigned int value = 0;
};

struct Strike{};

struct Spare{};

using RollToken = std::variant<Pins, Strike, Spare>;

std::vector<std::string> splitString(const std::string_view str, const char delimiter) {
    std::vector<std::string> tokens;
    std::string token;

    for (const auto character : str) {
        if (character == delimiter) {
            if (!token.empty()) {
                tokens.push_back(token);
                token.clear();
            }
        } else {
            token += character;
        }
    }
    if (!token.empty()) {
        tokens.push_back(token);
    }
    return tokens;
}

std::string_view trimString(const std::string_view str) {
    const auto strBegin = str.find_first_not_of(" \t");
    if (strBegin == std::string_view::npos)
        return "";

    const auto strEnd = str.find_last_not_of(" \t");
    const auto strRange = strEnd - strBegin + 1;

    return str.substr(strBegin, strRange);
}

bool isDigit(const std::string_view str){
    return str.length() == 1 && std::isdigit(static_cast<unsigned char>(str[0]));
}


std::vector<RollToken> tokenizeRolls(const std::vector<std::string>& rawTokens) {
    std::vector<RollToken> tokens;

    for (const auto& rawToken : rawTokens) {
        auto trimmedToken = trimString(rawToken);
        if (trimmedToken == STRIKE_TOKEN) {
            tokens.push_back(Strike{});
        } 
        else if (trimmedToken == SPARE_TOKEN) {
            tokens.push_back(Spare{});
        } 
        else if (isDigit(trimmedToken)) {
            auto pins = static_cast<unsigned int>(trimmedToken[0] - '0');
            tokens.push_back(Pins{pins});
        } 
        else {
            throw std::runtime_error("Invalid token: " + std::string(trimmedToken));
        }
    }
    return tokens;
}


} // namespace


namespace BowlingGameParser {

BowlingGame parseFromString(const std::string_view input) {
    auto rawTokens = splitString(input, ',');
    auto parsedTokens = tokenizeRolls(rawTokens);

    std::vector<Roll> current_rolls;
    std::vector<Frame> frames;
    size_t tokenIndex = 0;

    while (frames.size() < 9 && tokenIndex < parsedTokens.size()) {
        const RollToken& token = parsedTokens[tokenIndex];

        std::visit(overloaded{
            [&](const Strike&) {
                if (!current_rolls.empty()) {
                    throw std::runtime_error("Strike found but frame already has rolls");
                }
                frames.push_back(Frame{{ Roll{10} }});
            },
            [&](const Spare&) {
                if (current_rolls.size() != 1) {
                    throw std::runtime_error("Spare found but frame does not have exactly one roll");
                }
                auto first = current_rolls[0].getPins();
                frames.push_back(Frame{{ current_rolls[0], Roll{10 - first} }});
                current_rolls.clear();
            },
            [&](const Pins& p) {
                current_rolls.push_back(Roll{p.value});
                if (current_rolls.size() == 2) {
                    frames.push_back(Frame{current_rolls});
                    current_rolls.clear();
                }
            }
        }, token);

        ++tokenIndex;
    }

    auto remainingRolls = parsedTokens.size() - tokenIndex;
    if (remainingRolls < 1 || remainingRolls > 3) {
        throw std::runtime_error("10th frame must have between 1 and 3 rolls, invalid number of rolls: " + std::to_string(remainingRolls));
    }

    while (tokenIndex < parsedTokens.size()) {
        const RollToken& token = parsedTokens[tokenIndex];

        std::visit(overloaded{
            [&](const Strike&) {
                current_rolls.push_back(Roll{10});
            },
            [&](const Spare&) {
                if (current_rolls.empty()) {
                    throw std::runtime_error("Spare cannot be first roll in 10th frame");
                }
                auto prev = current_rolls.back().getPins();
                current_rolls.push_back(Roll{10 - prev});
            },
            [&](const Pins& p) {
                current_rolls.push_back(Roll{p.value});
            }
        }, token);

        ++tokenIndex;
    }

    if (!current_rolls.empty()) {
        frames.push_back(Frame{current_rolls});
    }

    return BowlingGame{frames};
}

}

