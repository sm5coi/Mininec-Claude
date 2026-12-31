#ifndef LOAD_HPP
#define LOAD_HPP

#include <complex>
#include <vector>

// En last på en puls. Antingen fast impedans, R + jX ohm, eller en
// S-parameterlast, där impedansen är en kvot av två polynom i S = jw.
class Load
{
public:
    Load(int pulse, double resistance, double reactance);

    // Koefficienterna för S^0, S^1, ... Lika många i täljare och nämnare.
    Load(int pulse, const std::vector<double>& numerator, const std::vector<double>& denominator);

    int pulse() const { return m_pulse; }           // LP(I) i BASIC

    // Impedansen LR + j*LI vid frekvensen F i MHz. w räknas i 1e6 rad/s,
    // så L anges i mikrohenry och C i mikrofarad.
    std::complex<double> impedance(double F) const;

private:
    int m_pulse;
    std::complex<double> m_fixed;           // LA(1, I, 1) och LA(2, I, 1) i BASIC
    std::vector<double> m_numerator;        // LA(1, I, J) i BASIC, tom vid fast impedans
    std::vector<double> m_denominator;      // LA(2, I, J) i BASIC
};

#endif // LOAD_HPP
