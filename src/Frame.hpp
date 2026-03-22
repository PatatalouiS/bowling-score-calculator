#ifndef FRAME_HPP
#define FRAME_HPP

#include <vector>

#include "Roll.hpp"

class Frame{

  public:

        Frame(const std::vector<Roll>& rolls);

        ~Frame() = default;

        bool isStrike() const;

        bool isSpare() const;

        const std::vector<Roll>& getRolls() const {
            return m_rolls;
        }
        
  private:

        std::vector<Roll> m_rolls;

        static std::vector<Roll> validateFrame(const std::vector<Roll>& rolls);
};





#endif // FRAME_HPP