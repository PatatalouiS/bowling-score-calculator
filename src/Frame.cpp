#include "Frame.hpp"


Frame::Frame(const std::vector<Roll>& rolls) : m_rolls{validateFrame(rolls)} {}

std::vector<Roll> Frame::validateFrame(const std::vector<Roll>& rolls) {
    auto rolls_size = rolls.size();  

    if(rolls_size > 3 || rolls_size < 1) {
        throw std::invalid_argument("A frame must have between 1 and 3 rolls, invalid number of rolls: " + std::to_string(rolls_size));
    }

    if(rolls_size == 2) {
        auto total_pins = rolls[0].getPins() + rolls[1].getPins();
        if(total_pins > 10) {
            throw std::invalid_argument("A frame with two rolls cannot have more than 10 pins, invalid total: " + std::to_string(total_pins));
        }
    }

    // Need more validation for the case of 3 rolls (last frame) or edge cases like strike in first roll bubt two rolls present..

    return rolls;
}

bool Frame::isStrike() const {
    return m_rolls.size() >= 1 && m_rolls[0].getPins() == 10;
}

bool Frame::isSpare() const {
    return m_rolls.size() >= 2 && (m_rolls[0].getPins() + m_rolls[1].getPins() == 10);
}


