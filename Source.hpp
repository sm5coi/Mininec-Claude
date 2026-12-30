#ifndef SOURCE_HPP
#define SOURCE_HPP

#include <cmath>

// En spänningskälla på en puls
class Source
{
public:
    // Fasen anges i grader
    Source(int pulse, double magnitude, double phase)
        : m_pulse(pulse),
          m_real(magnitude * std::cos(phase * (M_PI / 180.0))),
          m_imag(magnitude * std::sin(phase * (M_PI / 180.0)))
    {
    }

    int pulse() const { return m_pulse; }      // E(J) i BASIC
    double real() const { return m_real; }     // L(J) i BASIC
    double imag() const { return m_imag; }     // M(J) i BASIC

private:
    int m_pulse;
    double m_real;
    double m_imag;
};

#endif // SOURCE_HPP
