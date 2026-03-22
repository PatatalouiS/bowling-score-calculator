#include <stdexcept>
#include <string>

#include "Roll.hpp"


Roll::Roll(const unsigned int pins) : m_pins{pins} {
    if (m_pins > 10) {
        throw std::invalid_argument(
            "Pins must be between 0 and 10, invalid value: " 
            + std::to_string(m_pins)
        );
    }
};

unsigned int Roll::getPins() const {
    return m_pins;
}