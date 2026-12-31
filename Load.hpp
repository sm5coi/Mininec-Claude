#ifndef LOAD_HPP
#define LOAD_HPP

// En last med fast impedans, R + jX ohm, på en puls
class Load
{
public:
    Load(int pulse, double resistance, double reactance)
        : m_pulse(pulse), m_R(resistance), m_X(reactance)
    {
    }

    int pulse() const { return m_pulse; }           // LP(I) i BASIC
    double resistance() const { return m_R; }       // LA(1, I, 1) i BASIC
    double reactance() const { return m_X; }        // LA(2, I, 1) i BASIC

private:
    int m_pulse;
    double m_R;
    double m_X;
};

#endif // LOAD_HPP
