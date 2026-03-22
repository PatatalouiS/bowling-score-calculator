#ifndef ROLL_HPP
#define ROLL_HPP


class Roll {

  public:

      Roll(const unsigned int pins);

      unsigned int getPins() const;

      ~Roll() = default;

  private:

      const unsigned int m_pins;
};

#endif // ROLL_HPP